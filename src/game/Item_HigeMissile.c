#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/Mtx44.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern signed char ItemObject_GetGroundTypeAt(void *, float *outGroundY, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
extern void GetSpawnPosition(void *, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);
extern void * DrawEffect_SpawnDirect(void *);
extern void Effect_ExplosionPiece_Update(void);
extern void Effect_Res76_MatrixSource_Init(void);
extern void RaceVoice_OnItemMove(float *pos);
extern int g_ccClass;

extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern float Rand_RangeFloat(float lo, float hi);
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec3_Copy(void *dst, void *src);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);

static void Item_Explode(ItemObject *self, ItemWorkCommon *sub)
{
    int i;
    unsigned char *e;
    Vec snd;

    for (i = 0; i < 3; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(e + 0x8C, &self->position);
            GetSpawnPosition(e + 0xA4, 0.0f, 0.0f,
                             0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
            Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 3;
            e[0x192] = 0;
            *(void **)(e + 0x11C) = sub->target;
            GetSpawnPosition(e + 0x120, 0.7f, 0.7f, 0.7f);
            e[0x193] = 1;
        }
    }
    snd = self->position;
    SoundMgr_PlaySE_Positional(0x87, &snd, 0);
    self->sprite.animated = 0;
    self->state = 3;
    self->step = 0;
}

static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub, Vec *g1, Vec *g2)
{
    float gy;

    switch (self->step) {
    case 0:
        *g1 = self->position;
        ItemObject_GetGroundTypeAt(g1, &sub->u14.groundY, 0);
        self->velocity.y = 0.0f;
        self->step++;
    case 1:
        break;
    }
    self->sprite.alpha = self->sprite.alpha - 0.1f;
    if (self->sprite.alpha < 0.0f) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    *g2 = self->position;
    if (ItemObject_GetGroundTypeAt(g2, &gy, 0)) {
        self->position.y = self->position.y + (gy - sub->u14.groundY);
        sub->u14.groundY = gy;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

static void Item_HigeMissile_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    float range;
    float speedCap;
    int collision;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        sub->fx = DrawEffect_SpawnDirect(Effect_Res76_MatrixSource_Init);
        self->subStep++;
    case 1:
        break;
    }
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    RaceVoice_OnItemMove(&self->position.x);
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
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
        self->state = 2;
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
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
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
            GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, 0, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 5;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, void *obj, int a, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void SpriteSlot_Container_Free(void *);
extern void Effect_ExplosionPiece_Update(void);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *src);

void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *sub)
{
    int i;
    unsigned char *e;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->child = ItemObject_AllocGabyou();
        self->sprite.animated = 1;
        self->sprite.alpha = 0.0f;
        self->subStep++;
    case 1:
        break;
    }
    Item_RenderFlyingFromKart(self, sub->child, 1, 1.0f, 2.6179934f, 1.5f);
    if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    switch (sub->launch) {
    case 1:
        self->sprite.animated = 1;
        sub->launch = 0;
        SpriteSlot_Container_Free(sub->child);
        sub->child = 0;
        for (i = 0; i < 6; i++) {
            e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e) {
                Vec3_Copy(e + 0x8C, &self->position);
                GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, 1.0f);
                Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                e[0x191] = 1;
                *(void **)(e + 0x11C) = sub->driver;
                GetSpawnPosition(e + 0x120, 1.0f, 1.0f, 1.0f);
            }
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
        Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
        self->step++;
        self->subStep = 0;
        break;
    case 2:
        sub->launch = 0;
        SpriteSlot_Container_Free(sub->child);
        sub->child = 0;
        self->sprite.alpha = 0.0f;
        self->state = 3;
        self->step = 0;
        break;
    default:
        Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
        break;
    }
}

typedef struct Mtx34 { float m[3][4]; } Mtx34;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_HigeMissile_Launch(ItemObject *self, ItemWorkCommon *sub);
extern void Item_HigeMissile_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *kart);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void DrawEffect_Free(void *e);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void Matrix4_Identity(Mtx44 *m);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, Mtx44 *dst, Mtx44 *src);
extern void Mtx44_Scale_PerAxis(Mtx44 *dst, Mtx44 *src, float x, float y, float z);
extern void Matrix4_PreMultiplyRotY(float a, Mtx44 *dst, Mtx44 *src);
extern void Mtx44_Translate(Mtx44 *dst, Mtx44 *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(Mtx34 *dst, Mtx44 *src);
extern void VfxEffect_UpdateChildSpinMatrix_Helper(void *e, Mtx34 *m);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_HigeMissile(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Mtx34 m34;
    Vec pos;
    Vec rot;
    Vec tp;
    Vec c;
    Vec t;
    Vec f5b;
    Vec f5a;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x80);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            Item_HigeMissile_Launch(self, sub);
            break;
        case 1:
            Item_HigeMissile_Homing(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            switch (self->step) {
            case 0:
                Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
                Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
                self->step++;
            case 1:
                break;
            }
            c = sub->anchor;
            Vec3_AddNormalizedXZ(self, &sub->vel, &c);
            Mtx44_GetTranslation_RowMajor(&t, KartDriver_GetKartRootMtx(sub->target));
            Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
            if (sub->timers[0] == 0) {
                if (sub->u00.directHit != 0) {
                    ItemHit_Dispatch(self, 0, &self->position, sub->target);
                }
                Item_Explode(self, sub);
            }
            break;
        case 4:
            Item_Explode(self, sub);
            break;
        case 6:
            Item_HigeMissile_OrbitBack(self, sub);
            break;
        case 7:
            Item_Explode(self, sub);
            break;
        case 5:
            Item_TickFall(self, sub, &f5a, &f5b);
            break;
        }
        break;
    case 3:
        if (sub->fx != 0) {
            DrawEffect_Free(sub->fx);
        }
        sub->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    if (sub->fx != 0) {
        Matrix4_Identity(&m);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 0.5f, &m, &m);
        Mtx44_Scale_PerAxis(&m, &m, self->scale, self->scale, self->scale);
        Matrix4_PreMultiplyRotY(self->rotation.y, &m, &m);
        tp = self->position;
        Mtx44_Translate(&m, &m, &tp);
        DbgScene_CopyMatrix3x4Transpose(&m34, &m);
        VfxEffect_UpdateChildSpinMatrix_Helper(sub->fx, &m34);
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

