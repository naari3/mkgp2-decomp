/* 0x8010DA90..0x8010EA84: the item seal missile (ITEM_ITEM_FUUIN_MISILE,
 * it_e_00_item_seal.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* The item fuuin misile (ITEM_ITEM_FUUIN_MISILE, it_e_00_item_seal.dat), the
 * item-seal missile. Held until used, then thrown (speed 5) and flying for
 * 300 frames, steering by ItemObject::HomingScanAndSteer
 * (Item_ItemFuuinMisile_HeldThrown). On a kart it bounces off it, delivers
 * the hit (the seal) when the rebound ends if it struck directly
 * (directHit), then pops up and fades (Item_ItemFuuinMisile_HitRebound);
 * pushed, it circles the pusher; an item, a wall, a fall or the end of its
 * time make it drop and fade (Item_TickFallFade). */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_ItemFuuinMisile_HitRebound(ItemObject *self, ItemWorkCommon *work);
void Item_ItemFuuinMisile_HeldThrown(ItemObject *self, ItemWorkCommon *work);

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out) and fades. */
static void Item_TickFallFade(ItemObject *self, ItemWorkCommon *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->tetherScale);
        self->BeginFallFade(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->FallUnlessTimeout(-0.1f);
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->tetherScale);
    }
    self->EaseScale(0.6f);
}

/* The missile's states: held and thrown at its target; it rebounds off the
 * kart it hits, circles a kart that pushes it, and else falls and fades. */
void Item_Tick_ItemFuuinMisile(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_E_00_ITEM_SEAL);
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
    case ITEM_STATE_ACTIVE:
        Item_ItemFuuinMisile_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_ItemFuuinMisile_HitRebound(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_ItemFuuinMisile_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_ItemFuuinMisile_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFallFade(self, work);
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
        self->HoldOnHandJoint(work->driver, 3.0f, DEG_TO_RAD(135.0f), 0.5f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls (SE_ITEM_HIT), and turns into the reaction its collision gives. */
void Item_ItemFuuinMisile_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    Vec normal;
    int hit;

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
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->RunOn();
        self->EaseScale(0.6f);
        self->HomingScanAndSteer(&self->rotation.y, 0);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                self->SayHeld(work->driver);
            }
            self->EndHit(&work->target, &work->directHit, hit);
            self->ReactToKart(hit);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                self->FaceVelocity();
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&normal)) {
            Item_BounceOffWall(0.2f, 2.0f, self, normal, SE_ITEM_HIT, HITFX_MEDIUM);
            self->FaceVelocity();
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY)) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOut(work->timers[0]);
        break;
    }
}

/* After a kart hit: hits that kart (SE_SEAL_MISSILE_HIT), bounces off it and
 * fades. */
void Item_ItemFuuinMisile_HitRebound(ItemObject *self, ItemWorkCommon *work) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
        if (work->timers[0] == 0) {
            if (work->directHit) {
                self->DispatchHit(0, &self->position, work->target);
            }
            Vec pos = self->position;
            SoundMgr_PlaySE_Positional(SE_SEAL_MISSILE_HIT, pos);
            self->step = ITEM_REBOUND_FADE;
            self->subStep = 0;
        }
        break;
    case ITEM_REBOUND_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            work->anchor.y = 2.0f;
            work->anchor.x *= 0.1f;
            work->anchor.z *= 0.1f;
            work->timers[0] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        work->anchor.y += -0.1f;
        Vec3_Add_DestFirst(&work->vel, &work->vel, &work->anchor);
        if (work->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
        }
        break;
    }
    work->target->GetRootPosition(&t);
    Vec3_Add_DestFirst(&self->position, &t, &work->vel);
    self->EaseScale(0.6f);
    self->HideInFirstPerson(work->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 0.6f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
