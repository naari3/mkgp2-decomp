#include "game/voice/RaceVoice.h"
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

extern signed char ItemObject_GetGroundTypeAt(struct Vec *, float *outY, int a);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue


static void Item_UsaMimi_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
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
    case 0:
        self->step++;
    case 1:
        self->velocity.y += (-0.1f);
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            if (self->position.y - 3.0f * self->scale < groundY) {
                self->position.y = groundY + 3.0f * self->scale;
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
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

extern void CarrotItemEffect_Update(void);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(void));
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *self, void *a, Vec b) { Vec3_AddNormalizedXZ(self, a, &b); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, void *, int a);
static inline void SoundMgr_PlaySE_Positional_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_Positional(se, &pos, ch); }
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByValue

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
    case 0:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case 1:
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
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif

void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    float range;
    float speedCap;
    int collision;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == CCCLASS_50) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (collision == 1) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 0;
        return;
    case 2:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.x *= 0.6f;
        self->velocity.z *= 0.6f;
        self->velocity.y = 2.0f;
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 1;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),self->position, self->velocity);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if ((int)self->hitSource == 1) {
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.1f;
            self->velocity.z *= 0.1f;
            SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        Item_BounceOffWall(0.1f, 2.0f, self, wallResult, 0xcb, 2);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->velocity.y = 2.0f;
    self->velocity.x *= 0.1f;
    self->velocity.z *= 0.1f;
    self->state = ITEM_STATE_REACT;
    self->step = 0;
    self->mode = 5;
}

extern void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *sub);
extern void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *sub);
extern void SpriteSlot_Container_Free(ItemObject *self);

void Item_Tick_UsaMimi(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8E);
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 2.7925262f, 1.5f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    sub->launch = 0;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    Item_InitLaunchFromKart(1e+01f, 0.0f, self, 0);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub->launch = 0;
                    self->sprite.animated = 0;
                    self->state = ITEM_STATE_DONE;
                    self->step = 0;
                    break;
                }
                break;
            }
            break;
        case 1:
            Item_UsaMimi_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            Item_UsaMimi_HitRebound(self, sub);
            break;
        case 1:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case 4:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case 6:
            Item_UsaMimi_OrbitBack(self, sub);
            break;
        case 7:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        case 5:
            Item_UsaMimi_DropAndFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

