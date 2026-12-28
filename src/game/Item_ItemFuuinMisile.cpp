/* 0x8010DA90..0x8010EA84: the item seal missile (ITEM_ITEM_FUUIN_MISILE,
 * it_e_00_item_seal.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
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

/* The item fuuin misile (ITEM_ITEM_FUUIN_MISILE, it_e_00_item_seal.dat),
 * the item-seal missile. Held until used, then thrown (speed 5) and flying
 * for 300 frames, steering by Item_HomingScanAndSteer
 * (Item_ItemFuuinMisile_HeldThrown). On a kart it bounces off it, delivers
 * the hit (the seal) when the rebound ends if it struck directly
 * (u00.directHit), then pops up and fades
 * (Item_ItemFuuinMisile_HitRebound); a kart that holds it off sends it back
 * to its owner; pushed, it circles the pusher; an item, a wall, a fall or
 * the end of its time make it drop and fade (Item_TickFallFade). */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_ItemFuuinMisile_HitRebound(ItemObject *self, ItemWorkCommon *sub);
void Item_ItemFuuinMisile_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out) and fades. */
static inline void Item_TickFallFade(ItemObject *self, ItemWorkCommon *sub) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u18.tetherScale, 0);
        if (self->mode != ITEM_REACT_TIMEOUT) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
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
        self->position.y = self->position.y + (gy - sub->u18.tetherScale);
        sub->u18.tetherScale = gy;
    }
    Item_EaseScale(self, 0.6f);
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
 * off walls (sound 0xCB), and turns into the reaction its collision gives. */
void Item_ItemFuuinMisile_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    Vec n;
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(3.0f, 2.356194f, 0.5f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case 2:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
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
        Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        Item_EaseScale(self, 0.6f);
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        hit = ItemCollision_Check(self);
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
            if (hit == ITEMCOLL_HIT) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            if (hit != ITEMCOLL_HELD) {
                Item_React(self, ITEM_REACT_HIT_KART);
            } else {
                Item_React(self, ITEM_REACT_TETHER);
            }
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
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            Item_BounceOffWall(0.2f, 2.0f, self, n, 0xCB, 2);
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

/* After a kart hit: hits that kart (sound 0x9A), bounces off it and
 * fades. */
void Item_ItemFuuinMisile_HitRebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        if (sub->timers[0] == 0) {
            if (sub->u00.directHit) {
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
            }
            Vec pos = self->position;
            SoundMgr_PlaySE_Positional(0x9A, pos, 0);
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 2:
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
    Item_EaseScale(self, 0.6f);
    if (Kart_IsFirstPersonViewer(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void Item_ItemFuuinMisile_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self,
                                    &sub->u14.tether)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_ItemFuuinMisile_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 0.6f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}
