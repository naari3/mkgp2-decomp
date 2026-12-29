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

/* The item fuuin misile (ITEM_ITEM_FUUIN_MISILE, it_e_00_item_seal.dat), the
 * item-seal missile. Held until used, then thrown (speed 5) and flying for
 * 300 frames, steering by ItemObject::HomingScanAndSteer
 * (Item_ItemFuuinMisile_HeldThrown). On a kart it bounces off it, delivers
 * the hit (the seal) when the rebound ends if it struck directly
 * (u00.directHit), then pops up and fades (Item_ItemFuuinMisile_HitRebound);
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
        ItemObject_GetGroundTypeAt(self->position, &sub->u18.tetherScale, 0);
        Item_SetFadeDelay(self, &sub->timers[0]);
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y += (gy - sub->u18.tetherScale);
        sub->u18.tetherScale = gy;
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
        Item_StartActiveWithPriority(self, 2);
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
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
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
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(3.0f, DEG_TO_RAD(135.0f), 0.5f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->AccelClampVelocity(g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        self->EaseScale(0.6f);
        self->HomingScanAndSteer(&self->rotation.y, 0);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            Item_NoteDirectHit(&sub->u00.directHit, hit);
            Item_ReactToKart(self, hit);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &sub->timers[1], 5);
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&n, 0)) {
            Item_BounceOffWall(0.2f, 2.0f, self, n, SE_ITEM_HIT, HITFX_MEDIUM);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            Item_HitOffAndReact(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY)) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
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
            if (sub->u00.directHit) {
                self->DispatchHit(0, &self->position, sub->target);
            }
            Vec pos = self->position;
            SoundMgr_PlaySE_Positional(SE_SEAL_MISSILE_HIT, pos, 0);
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
            if (Item_FadeStep(self, 0.05f)) {
                Item_Finish(self);
                return;
            }
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    self->EaseScale(0.6f);
    Item_HideInFirstPerson(self, sub->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    Item_ReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 0.6f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
