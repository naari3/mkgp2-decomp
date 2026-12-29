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
static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* The ball bursts: its cloud takes over the alias, place and owner, and
 * the ball is done. */
static void BikuuriBall_Burst(ItemObject *self, ItemWorkCommon *sub) {
    ItemObject *o = ItemObject_SpawnWithAlias(ITEM_BIKUURI_BALL_HIT);
    if (o) {
        o->common.SetAliasFrom(*sub);
        Vec3_Copy(&o->position, &self->position);
        o->common.SetUserFrom(*sub);
    }
    self->Finish();
}

/* The surprise ball's tick: held and thrown, then its reaction (circle back
 * when pushed, else burst). */
void Item_Tick_BikuuriBall(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_03_SURPRISE_BALL);
        self->StartSpriteAnim(3);
        self->StartActiveWithPriority(3);
    case ITEM_STATE_ACTIVE:
        Item_BikuuriBall_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_BikuuriBall_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_BikuuriBall_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_LANDED:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            BikuuriBall_Burst(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* In the hand until thrown (or discarded); then it falls homing for up to
 * 60 frames and reacts to karts, items, pushes, walls and landing. */
void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    int landed;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->ShowFadingIn();
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 1.0f, self, ITEMHOLD_FADE_IN);
            self->HideInFirstPerson(sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->Throw(&sub->launch, 1.0f, DEG_TO_RAD(-2.0f), 0);
                break;
            case ITEM_LAUNCH_DISCARD:
                self->Finish();
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            sub->timers[0] = 60;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.1f;
        self->HomingScanAndSteer(&self->rotation.y, 1);
        self->EaseScale(1.0f);
        collision = self->CheckCollision();
        switch (collision) {
        case ITEMCOLL_HIT:
            Item_SayHit(self, sub->driver);
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) {
                Item_SayBlocked(self, sub->driver);
            }
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) {
                Item_SayHeld(self, sub->driver);
            }
            self->StrikeAndEnd(collision, &sub->target);
            if (collision != ITEMCOLL_HELD) {
                self->Stop();
                self->React(ITEM_REACT_HIT_KART);
                return;
            }
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_DEFLECTED:
            Item_SayDeflected(self, sub->driver);
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(sub->timers[1]);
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
        if (sub->timers[0] == 0) {
            self->HitOffAndReact(ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    self->ReturnToOwner(&sub->tether, &sub->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    self->OrbitHitter(&sub->anchor, &sub->timers[0], 1.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
