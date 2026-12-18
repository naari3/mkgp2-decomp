/* ---- Item_Kamen.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/Mtx44.h"
#include "game/types/CameraView.h"

extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Vec3_ToYaw(void *);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec3_Copy(void *dst, void *src);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *target);
extern unsigned char * DrawEffect_SpawnDirect(void *);
extern void Effect_ExplosionPiece_Update(void);
extern float Rand_RangeFloat(float lo, float hi);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, void *, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
static const Vec sTargetOffset = { 0.0f, 20.0f, 10.0f };
extern const double lbl_806D6C88;
extern const double lbl_806D6C90;

static inline float Item_sqrtf(float x)
{
    static const double _half = 0.5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = _half * guess * (_three - x * (guess * guess));
        guess = _half * guess * (_three - x * (guess * guess));
        guess = _half * guess * (_three - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static inline void PlaySE(ItemObject *self)
{
    Vec sePos;
    sePos = self->position;
    SoundMgr_PlaySE_Positional(0x87, &sePos, 0);
}

static inline void ApplyKartTransform(ItemObject *self, ItemWorkCommon *sub)
{
    float m2[4][4];
    Mtx_TransposeToMtx44(m2, KartDriver_GetKartRootMtx(sub->target));
    Mtx44_TransformVec3(&self->position, m2, sub->anchor);
}

void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *sub)
{
    Vec tgt = sTargetOffset;
    float m[4][4];
    float l1;
    float l2;
    float s;
    float yaw;
    float yaw2;
    int i;
    unsigned char *e;

    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        sub->u14.f = 0.0f;
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
        Mtx44_Inverse_GaussJordan(m, m);
        Mtx44_TransformVec3(&sub->anchor, m, self->position);
        self->step++;
    case 1:
        sub->u14.f += 0.1f;
        l1 = Item_sqrtf(sub->anchor.x * sub->anchor.x + sub->anchor.z * sub->anchor.z);
        l2 = Item_sqrtf(tgt.x * tgt.x + tgt.z * tgt.z);
        s = l2 * sub->u14.f + l1 * (1.0f - sub->u14.f);
        sub->anchor.x = s * (sub->anchor.x / l1);
        sub->anchor.z = s * (sub->anchor.z / l1);
        yaw = Vec3_ToYaw(&sub->anchor);
        yaw2 = Vec3_ToYaw(&tgt);
        Vec2_RotateY(&sub->anchor, &sub->anchor,
                     (yaw2 * sub->u14.f + yaw * (1.0f - sub->u14.f)) - yaw);
        sub->anchor.y = tgt.y * sub->u14.f + sub->anchor.y * (1.0f - sub->u14.f);
        if (1.0f < sub->u14.f) {
            sub->u14.f = 1.0f;
            Vec3_Copy(&sub->anchor, &tgt);
            sub->timers[0] = 20;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 9, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 5.0f);
            self->step++;
        }
        break;
    case 2:
        if (sub->timers[0] == 0) {
            sub->timers[0] = 5;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            self->step++;
        }
        break;
    case 3:
        sub->anchor.z = sub->anchor.z - 2.0f;
        sub->anchor.y = sub->anchor.y - 1.0f;
        if (sub->timers[0] == 0) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (e) {
                    Vec3_Copy(e + 0x8C, &self->position);
                    GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-1.8e+02f, 1.8e+02f));
                    Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-1.8e+02f, 1.8e+02f));
                    e[0x190] = 1;
                    e[0x191] = 2;
                    e[0x192] = 1;
                    *(int *)(e + 0x11C) = (int)sub->target;
                    GetSpawnPosition(e + 0x120, 1.0f, 1.0f, 1.0f);
                    e[0x193] = 1;
                }
            }
            PlaySE(self);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    ApplyKartTransform(self, sub);
    Item_DecayVelocityScalar(self, 1.5f);
}

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern signed char ItemObject_GetGroundTypeAt(void *, float *outGroundY, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(float *pos);
extern int ItemCollision_Check(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void *ItemObject_AllocFromPool(void (*fn)(void));
extern void KartPair3ArmUpdate(void);
extern void EffectActor_BindKartTargetPair(void *o, void *a, void *b);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#endif
extern void Vec3_Add_DestFirst(void *, void *, void *);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, float *normal, int se, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, void *);
extern int ItemAlias_HitRemapLookup(int itemId);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double);
extern int g_ccClass;

void Item_Kamen_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec posCopy;
    Vec sePos2;
    Vec localPos;
    Vec localVel;
    Vec sePos4;
    Vec wallVec;
    Vec sePos7;
    float range;
    float speedCap;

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
        sub->u18.f = 0.0f;
        self->subStep++;
    case 1:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    switch (ItemCollision_Check(self)) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 2:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.x *= 0.2f;
        self->velocity.z *= 0.2f;
        self->velocity.y = 2.0f;
        sePos2 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos2, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 1;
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
            Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->hitImpulse.x);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            sePos4 = self->position;
            SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos4, 0);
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
    if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        wallVec = wallResult;
        Item_BounceOffWall(0.2f, 2.0f, self, (float *)&wallVec, 0, 0);
        sePos7 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos7, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    self->position.y = self->position.y - 1.5f * (float)sin(sub->u18.f);
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    sub->u18.f = BuildOrientationFromYaw(0.26179934f + sub->u18.f);
    self->position.y = 1.5f * (float)sin(sub->u18.f) + self->position.y;
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern int Rand_RangeIntMax(int max);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void Item_Kamen_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *sub);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);
extern float Vec3_PitchTo(void *a, void *b);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern void Matrix4_Identity(Mtx44 *m);
extern void Mtx44_Scale_Uniform(float s, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotZ(float a, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotX(float a, Mtx44 *dst, Mtx44 *src);
extern void Matrix4_PreMultiplyRotY(float a, Mtx44 *dst, Mtx44 *src);
extern void Mtx44_Translate(Mtx44 *dst, Mtx44 *src, Vec *v);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, Mtx44 *src);

extern CameraView g_drawEffectCamera;
extern int g_gameMode;

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        self->rotation.z = 0.785398f;
        sub->timers[0] = 10;
        self->step++;
    case 1:
        self->velocity.y += -0.1f;
        Item_DecayVelocityScalar(self, 2.0f);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
        }
        break;
    }
}

void Item_Tick_Kamen(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Vec tp;
    Vec g;
    Vec *cam;
    float pitch;
    float yaw;

    switch (self->state) {
    case 0:
        if (g_gameMode == 2) {
            self->variant = 0;
        } else {
            self->variant = Rand_RangeIntMax(2);
        }
        switch (self->variant) {
        case 0:
            SpriteSlot_InitNonLoop(&self->sprite, 0x8A);
            break;
        case 1:
            SpriteSlot_InitNonLoop(&self->sprite, 0x8B);
            break;
        case 2:
            SpriteSlot_InitNonLoop(&self->sprite, 0x8C);
            break;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        self->subStep = 0;
    case 1:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    self->sprite.alpha = 0.0f;
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                    self->step++;
                    self->subStep = 0;
                    break;
                case 2:
                    sub->launch = 0;
                    self->sprite.animated = 0;
                    self->state = 3;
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
            Item_Kamen_Homing(self, sub);
            break;
        }
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_Kamen_StickToKart(self, sub);
            break;
        case 1:
            Item_TickSpinFall(self, sub);
            break;
        case 4:
            Item_TickSpinFall(self, sub);
            break;
        case 6:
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
            break;
        case 7:
            Item_TickSpinFall(self, sub);
            break;
        case 5:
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
                    self->state = 3;
                    self->step = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    cam = &g_drawEffectCamera.eye;
    pitch = Vec3_PitchTo(&self->position, cam);
    yaw = Vec3_HorizontalYawTo(&self->position, cam);
    Matrix4_Identity(&m);
    Mtx44_Scale_Uniform(self->scale, &m, &m);
    Matrix4_PreMultiplyRotZ(self->rotation.z, &m, &m);
    Matrix4_PreMultiplyRotX(pitch, &m, &m);
    Matrix4_PreMultiplyRotY(yaw, &m, &m);
    tp = self->position;
    Mtx44_Translate(&m, &m, &tp);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, &m);
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

/* ---- Item_Tick_MameDrink.c ---- */
#pragma push
#pragma use_lmw_stmw off
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void Effect_BindRes25_Init(void);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *e, Vec pos, float scale, float yaw);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *e, Vec pos, float scale, float yaw) { Effect_BuildYawPitchScaleMtx_48(e, &pos, scale, yaw); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *self);
extern int g_mameDrinkSpriteClass;
extern float lbl_806D6CD0;
extern float g_mameDrinkHandHeight;
extern float g_mameDrinkHandYaw;
extern float g_mameDrinkHandScale;
extern float g_mameDrinkFxHeight;
extern float g_mameDrinkFxScale;

void Item_Tick_MameDrink(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    float m[4][4];
    Vec pos;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, (unsigned char)g_mameDrinkSpriteClass);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = lbl_806D6CD0;
        w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
        self->state = 1;
    case 1:
        break;
    }
    GabyouItem_BuildLocalTransformFromHandJoint(g_mameDrinkHandHeight, g_mameDrinkHandYaw, g_mameDrinkHandScale, self, 1);
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (w->fx) {
        GetSpawnPosition(&pos, lbl_806D6CD0, g_mameDrinkFxHeight, lbl_806D6CD0);
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&pos, m, pos);
        if (self->sprite.animated) {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_mameDrinkFxScale, self->sprite.alpha);
        } else {
            Effect_BuildYawPitchScaleMtx_48(w->fx, pos,
                self->scale * g_mameDrinkFxScale, lbl_806D6CD0);
        }
    }
    if (w->launch) {
        if (w->fx) {
            (w->fx)[0xC9] = 1;
        }
        w->fx = 0;
        SpriteSlot_Container_Free(self);
    }
}
#pragma pop
