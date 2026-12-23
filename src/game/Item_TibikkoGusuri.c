#include "game/voice/RaceVoice.h"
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

extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
#include "game/DrawEffectHitFx.h"
extern unsigned char * DrawEffect_SpawnDirect(void *);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);

extern signed char ItemObject_GetGroundTypeAt(void *, float *outGroundY, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, void *);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);

static void Item_TickGroundFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec g;

    switch (self->step) {
    case 0:
        g = self->position;
        ItemObject_GetGroundTypeAt(&g, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        self->step++;
    case 1:
        Item_DecayVelocityScalar(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY);
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
        }
        break;
    }
}

static void Item_TibikkoGusuri_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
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

void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub)
{
    Vec t;
    Vec dir;
    Vec pos;
    int i;
    float r;
    unsigned char *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    dir = sub->anchor;
    Vec3_AddNormalizedXZ(self, &sub->vel, &dir);
    Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        for (i = 0; i < 3; i++) {
            e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e) {
                Vec3_Copy((Vec *)(e + 0x8C), &self->position);
                r = 0.6f * Rand_RangeFloat(0.7f, 1.3f);
                GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f, r);
                Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat((-60.0f), 0.0f));
                Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                e[0x190] = 1;
                e[0x191] = 3;
                *(void **)(e + 0x11C) = sub->target;
                e[0x192] = 0;
                GetSpawnPosition((Vec *)(e + 0x120), 0.5f, 1.0f, 1.0f);
                e[0x193] = 1;
            }
            pos = self->position;
            SoundMgr_PlaySE_Positional(0x87, &pos, 0);
        }
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

extern signed char ItemObject_GetGroundTypeAt(void *, float *outGroundY, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
#include "game/ItemAlias.h"
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, void *);

void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    float range;
    float speedCap;
    int collision;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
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
    Item_DecayVelocityScalar(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (collision == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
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
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        (float *)&localPos, (float *)&localVel);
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
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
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
    if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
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
    self->state = ITEM_STATE_REACT;
    self->step = 0;
    self->mode = 5;
}

extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Item_TibikkoGusuri_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_TibikkoGusuri_HitRebound(ItemObject *self, ItemWorkCommon *sub);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

static inline void Item_Explode(ItemObject *self)
{
    int i;
    unsigned char *e;
    Vec snd;

    for (i = 0; i < 3; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy((Vec *)(e + 0x8C), &self->position);
            GetSpawnPosition((Vec *)(e + 0xA4), 0.0f, 0.0f,
                             0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
            Vec2_RotateY((Vec *)(e + 0xA4), (Vec *)(e + 0xA4), 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 3;
            e[0x192] = 0;
            GetSpawnPosition((Vec *)(e + 0x120), 0.5f, 1.0f, 1.0f);
            e[0x193] = 1;
        }
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0x87, &snd, 0);
    self->sprite.animated = 0;
    self->state = ITEM_STATE_DONE;
    self->step = 0;
}

void Item_Tick_TibikkoGusuri(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Vec pos;
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x89);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(2.0f, 2.9670591f, 1.2f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                    self->sprite.alpha = 0.0f;
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub->launch = 0;
                    self->sprite.animated = 0;
                    self->state = ITEM_STATE_DONE;
                    self->step = 0;
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                    break;
                }
                break;
            }
            break;
        case 1:
            Item_TibikkoGusuri_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            Item_TibikkoGusuri_HitRebound(self, sub);
            break;
        case 4:
            Item_Explode(self);
            break;
        case 6:
            Item_TibikkoGusuri_OrbitBack(self, sub);
            break;
        case 7:
            Item_Explode(self);
            break;
        case 5:
            Item_TickGroundFade(self, sub);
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
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

