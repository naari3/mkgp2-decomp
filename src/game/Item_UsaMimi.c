#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/byvalue/ItemObject_GetGroundTypeAt.h"


static void Item_UsaMimi_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += (-0.1f);
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            if (self->position.y - 3.0f * self->scale < groundY) {
                self->position.y = groundY + 3.0f * self->scale;
                Item_Stop(self);
                sub->timers[0] = 10;
                self->step++;
            }
        } else {
            self->step = 3;
        }
        break;
    case 2:
        self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                return;
            }
        }
        break;
    case 3:
        self->velocity.y += (-0.1f);
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        }
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

#include "game/DrawEffectSpriteFx.h"
extern struct ItemObject *ItemObject_AllocFromPool(void (*fn)(struct ItemObject *)); /* with ItemObjectManager.h in place of this copy the unit does not build the same */
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/byvalue/Vec3_AddNormalizedXZ.h"
#include "game/SoundMgr_SE.h"

static inline void SetForward(void *p, float z)
{
    GetSpawnPosition(p, 0.0f, 0.0f, z);
}

void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec root;
    Vec hand;
    int i;
    ItemObject *carrot;
    DrawEffect *e;

    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(sub->target));
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        if (sub->timers[0] == 0) {
            if (sub->u00.directHit) {
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
                carrot = ItemObject_AllocFromPool(CarrotItemEffect_Update);
                carrot->common.target = sub->target;
            }
            Mtx44_GetTranslation_RowMajor(&hand, KartDriver_GetJointByIdx(sub->target, 0xF));
            for (i = 0; i < 5; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e) {
                    Vec3_Copy(&e->pos, &hand);
                    SetForward(&e->vel, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat((-60.0f), 0.0f));
                    Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                    e->flags[0] = 0;
                    e->flags[1] = 1;
                    e->driver = sub->target;
                    e->flags[2] = 1;
                    GetSpawnPosition(&e->offset, 1.0f, 1.0f, 1.0f);
                    e->flags[3] = 1;
                }
            }
            SoundMgr_PlaySE_Positional(0x87, self->position, 0);
            self->step++;
        }
        break;
    case 2:
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        }
        break;
    }
    Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
    Vec3_Add_DestFirst(&self->position, &root, &sub->vel);
    Item_DecayVelocityScalar(self, 2.0f);
}

#include "game/ItemAlias.h"
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"
#include "game/byvalue/Item_BounceOffWall.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemPlaceSprite.h"

void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    int collision;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    Item_AccelForClass(self, 17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
        Item_HitOffKeepTarget(self, &sub->target);
        if (collision == ITEMCOLL_HIT) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        Item_HitOff(self);
        self->velocity.x *= 0.6f;
        self->velocity.z *= 0.6f;
        self->velocity.y = 2.0f;
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        Item_React(self, ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),self->position, self->velocity);
        Item_FlyFreeFor(self, &sub->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_KnockUp(self, 0.1f);
            SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        Item_HitOff(self);
        Item_BounceOffWall(0.1f, 2.0f, self, wallResult, 0xcb, 2);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOff(self);
        Item_Finish(self);
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOff(self);
    Item_PopUp(self, 0.1f);
    Item_React(self, ITEM_REACT_TIMEOUT);
}

extern void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub);
extern void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub);
extern void SpriteSlot_Container_Free(ItemObject *self); /* with ItemObjectManager.h in place of this copy the unit does not build the same */

void Item_Tick_UsaMimi(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8E);
        Item_StartActiveWithPriority(self, 2);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                Item_ShowFadingIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 2.7925262f, 1.5f, self, 1);
                Item_HideDuringCoinJump(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    Item_Throw(self, &sub->launch, 1e+01f, 0.0f, 0);
                    break;
                case 2:
                    Item_Discard(self, &sub->launch);
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_RUN:
            Item_UsaMimi_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_UsaMimi_HitRebound(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_UsaMimi_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    Item_PlaceSprite(self);
    ItemObject_TickTimers(sub->timers);
}

