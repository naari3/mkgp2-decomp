/* 0x8010DA90..0x8010EA84: the item seal missile (ITEM_ITEM_FUUIN_MISILE,
 * it_e_00_item_seal.dat). */
#include "game/DrawEffectCallbacks.h"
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
#include "game/KartJointPosition.h"

/* The item fuuin misile (ITEM_ITEM_FUUIN_MISILE, it_e_00_item_seal.dat), the
 * item-seal missile. Held until used, then thrown (speed 5) and flying for
 * 300 frames, steering by ItemObject::HomingScanAndSteer
 * (Item_ItemFuuinMisile_HeldThrown). On a kart it bounces off it, delivers
 * the hit (the seal) when the rebound ends if it struck directly
 * (directHit), then pops up and fades (Item_ItemFuuinMisile_HitRebound);
 * pushed, it circles the pusher; an item, a wall, a fall or the end of its
 * time make it drop and fade (Item_TickFallFade). */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_ItemFuuinMisile_HitRebound(ItemObject *self, ItemWorkCommon *sub);
void Item_ItemFuuinMisile_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out) and fades. */
static void Item_TickFallFade(ItemObject *self, ItemWorkCommon *sub) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->tetherScale);
        self->BeginFallFade(&sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->FallUnlessTimeout(-0.1f);
    if (ItemObject_GetGroundTypeAt(self->position, &gy)) {
        self->position.y += gy - sub->tetherScale;
        sub->tetherScale = gy;
    }
    self->EaseScale(0.6f);
}

/* The missile's states: held and thrown at its target; it rebounds off the
 * kart it hits, circles a kart that pushes it, and else falls and fades. */
void Item_Tick_ItemFuuinMisile(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_E_00_ITEM_SEAL);
        self->StartActiveWithPriority(2);
    case ITEM_STATE_ACTIVE:
        Item_ItemFuuinMisile_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_ItemFuuinMisile_HitRebound(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_ItemFuuinMisile_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_ItemFuuinMisile_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFallFade(self, sub);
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

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls (SE_ITEM_HIT), and turns into the reaction its collision gives. */
void Item_ItemFuuinMisile_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    Vec n;
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->ShowFadingIn();
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(3.0f, DEG_TO_RAD(135.0f), 0.5f, self, ITEMHOLD_FADE_IN);
            self->HideInFirstPerson(sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->Throw(&sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case ITEM_LAUNCH_DISCARD:
                self->Discard(&sub->launch);
                break;
            default:
                KartDriver_GetJointPosition(&sub->anchor, sub->driver, KARTJOINT_HAND);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &sub->groundY);
            sub->groundY = self->position.y - sub->groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->AccelForClass(17.0f, 22.0f);
        RaceVoice_OnItemMove(&self->position);
        self->EaseScale(0.6f);
        self->HomingScanAndSteer(&self->rotation.y, 0);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            Item_SayHit(self, sub->driver);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                Item_SayBlocked(self, sub->driver);
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                Item_SayHeld(self, sub->driver);
            }
            self->EndHit(&sub->target, &sub->directHit, hit);
            self->ReactToKart(hit);
            return;
        case ITEMCOLL_DEFLECTED:
            Item_SayDeflected(self, sub->driver);
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&sub->timers[1], 5);
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(sub->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&n)) {
            Item_BounceOffWall(0.2f, 2.0f, self, n, SE_ITEM_HIT, HITFX_MEDIUM);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->groundY)) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0) {
            self->HitOffAndReact(ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* After a kart hit: hits that kart (SE_SEAL_MISSILE_HIT), bounces off it and
 * fades. */
void Item_ItemFuuinMisile_HitRebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        if (sub->timers[0] == 0) {
            if (sub->directHit) {
                self->DispatchHit(0, &self->position, sub->target);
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
            sub->anchor.y = 2.0f;
            sub->anchor.x *= 0.1f;
            sub->anchor.z *= 0.1f;
            sub->timers[0] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        sub->anchor.y += -0.1f;
        Vec3_Add_DestFirst(&sub->vel, &sub->vel, &sub->anchor);
        if (sub->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    self->EaseScale(0.6f);
    self->HideInFirstPerson(sub->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    self->ReturnToOwner(&sub->tether, &sub->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    self->OrbitHitter(&sub->anchor, &sub->timers[0], 0.6f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
