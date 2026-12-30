/* 0x80111D8C..0x80112738: the surprise ball (ITEM_BIKUURI_BALL,
 * it_t_03_surprise_ball.dat). */
#include "game/DegToRad.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemReactInline.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"

#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* The bikuuri ball (ITEM_BIKUURI_BALL, it_t_03_surprise_ball.dat), the
 * surprise ball. Held until used, then tossed and falling for up to 60
 * frames, steering by ItemObject::HomingScanAndSteer
 * (Item_BikuuriBall_HeldThrown). Whatever it meets (a kart, an item, a wall,
 * the ground) or the end of its time make it burst into its cloud
 * (ITEM_BIKUURI_BALL_HIT, Item_Tick_BikuuriBallBurst in Item_Explosion.cpp);
 * pushed, it circles the pusher. */
static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *work);

/* The ball bursts: its cloud takes over the alias, place and owner, and
 * the ball is done. */
static void BikuuriBall_Burst(ItemObject *self, ItemWorkCommon *work) {
    self->LeaveHit(ITEM_BIKUURI_BALL_HIT, *work);
    self->Finish();
}

/* The surprise ball's tick: held and thrown, then its reaction (circle back
 * when pushed, else burst). */
void Item_Tick_BikuuriBall(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_03_SURPRISE_BALL);
        self->StartSpriteAnim(3);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_BikuuriBall_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            BikuuriBall_Burst(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_BikuuriBall_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            BikuuriBall_Burst(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_BikuuriBall_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            BikuuriBall_Burst(self, work);
            break;
        case ITEM_REACT_LANDED:
            BikuuriBall_Burst(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            BikuuriBall_Burst(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.0f, DEG_TO_RAD(165.0f), 1.0f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 1.0f, DEG_TO_RAD(-2.0f), 0);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Finish();
            break;
        }
        break;
    }
}

/* In the hand until thrown (or discarded); then it falls homing for up to
 * 60 frames and reacts to karts, items, pushes, walls and landing. */
void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    int landed;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            Timers_Start(work->timers, 60);
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->FallAndSteer();
        self->EaseScale(1.0f);
        collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, collision);
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) {
                self->SayHeld(work->driver);
            }
            self->StrikeAndEnd(collision, &work->target);
            if (collision != ITEMCOLL_HELD) {
                self->Stop();
                self->React(ITEM_REACT_HIT_KART);
                return;
            }
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[1] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHitStopping();
            return;
        }
        if (self->CheckWallCollision() != 0) {
            self->Stop();
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (self->AdvanceFallingDrop(0.0f, &landed, 0) && landed) {
            self->Stop();
            self->HitOffAndReact(ITEM_REACT_LANDED);
            return;
        }
        self->TimeOut(work->timers[0]);
        break;
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 1.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
