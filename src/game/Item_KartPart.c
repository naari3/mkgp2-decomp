#include "game/types/ItemObject.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"

/* The part model's base scale; the anim keys below scale it per axis. */
static const Vec sKartPartBaseScale = { 1.0f, 1.0f, 1.0f };

extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
#ifdef __MWERKS__
extern char ItemObject_GetGroundTypeAt(Vec pos, float *y, void *n);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Effect_Cluster16_Update(unsigned char *self);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void VfxEffect_InitVariantAndResetPos(void *e, int variant, float a, float b, float c);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern int g_ccClass;

void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w)
{
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            w->applyTransform = 0;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            if (self->kind != 0x5B) {
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, -0.785398f, 1.2f, self, 1);
            } else {
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, -0.26179934f, 1.2f, self, 1);
            }
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                w->applyTransform = 1;
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.alpha = 0.0f;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
            w->u18.groundY = self->position.y - w->u18.groundY;
            w->timers[0] = 300;
            w->timers[1] = 0;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            w->fx2 = DrawEffect_SpawnDirect(Effect_Cluster16_Update);
            VfxEffect_InitVariantAndResetPos(w->fx2, 0, 0.5f, 0.0f, 0.8f);
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == 0 ? 17.0f : 22.0f,
                                    g_ccClass == 0 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_DecayVelocityScalar(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                w->bounces = 1;
            } else {
                w->bounces = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            w->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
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
        if (Item_CheckWallCollision(self, 0, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u18.groundY) && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (w->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

typedef struct BurstIdx {
    unsigned char v[3][6];
} BurstIdx;

typedef struct BurstPos {
    Vec v[6];
} BurstPos;

typedef struct KartPartScaleKeys {
    float t[12];
    float v[12];
} KartPartScaleKeys;

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void DrawEffect_KartWheel_TripleChildSpawn(unsigned char *self);
extern void Effect_ExplosionPiece_Update(unsigned char *e);
extern void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w);
extern void Item_PrepareHitRebound(ItemObject *self, void *a, void *b, void *c);
#ifdef __MWERKS__
extern void Vec3_AddNormalizedXZ(ItemObject *self, void *a, Vec b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_AddNormalizedXZ(ItemObject *, void *, Vec *);
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *self, void *a, Vec b) { Vec3_AddNormalizedXZ(self, a, &b); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#endif
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void Vec3_Scale(float s, void *dst, void *src);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void DrawEffect_KartWheel_TripleChildUpdate(void *child, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_KartWheel_TripleChildUpdate(void *, Vec *, float, float);
static inline void DrawEffect_KartWheel_TripleChildUpdate_ByValue(void *child, Vec pos, float scale, float alpha) { DrawEffect_KartWheel_TripleChildUpdate(child, &pos, scale, alpha); }
#define DrawEffect_KartWheel_TripleChildUpdate DrawEffect_KartWheel_TripleChildUpdate_ByValue
#endif
extern void DrawEffect_ApplyScaleAndIntensity(void *e, Vec pos, float scale, float alpha);

KartPartScaleKeys g_kartPartScaleKeys[3] = {
    { { 0.0f, 8.0f, 17.0f, 25.0f, 33.0f, 41.0f, 70.0f, 78.0f, 88.0f, 97.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.5072f, 1.8807f, 1.6317f, 1.706f, 1.706f, 0.6193f, 1.0977f, 0.8751f, 0.999f, 1.0f } },
    { { 0.0f, 11.0f, 20.0f, 28.0f, 36.0f, 41.0f, 70.0f, 82.0f, 90.0f, 102.0f, 110.0f, 140.0f }, { 1.0f, 2.4396f, 1.381f, 1.7734f, 1.6317f, 1.6995f, 1.6995f, 0.5406f, 1.1039f, 0.8203f, 0.9998f, 1.0f } },
    { { 0.0f, 10.0f, 19.0f, 27.0f, 35.0f, 41.0f, 70.0f, 85.0f, 96.0f, 103.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.381f, 1.8801f, 1.6317f, 1.7006f, 1.7006f, 0.5498f, 1.1018f, 0.8584f, 1.0002f, 1.0f } }
};

/* The part breaks into six pieces: which piece model each one uses, by part
 * kind, and the pieces' scales. */
static inline void Item8010376C_SpawnPieces(ItemObject *self, ThrownItemWork *w)
{
    BurstIdx idx = { { { 0, 0, 1, 1, 2, 2 }, { 0, 0, 1, 1, 1, 1 }, { 0, 0, 5, 5, 5, 5 } } };
    BurstPos pos = { { { 1.5f, 1.5f, 1.5f }, { 0.3f, 0.2f, 0.3f }, { 0.5f, 0.0f, 1.0f },
                       { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.0f }, { 0.4f, 0.4f, 0.8f } } };
    unsigned char *e;
    int i;
    unsigned char k;

    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(e + 0x8C, &self->position);
            GetSpawnPosition(e + 0xA4, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(e + 0xA4, e + 0xA4, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e[0x190] = 1;
            e[0x191] = 2;
            *(void **)(e + 0x11C) = w->target;
            switch (self->kind) {
            case 0x5B:
                k = idx.v[0][i];
                break;
            case 0x5C:
                k = idx.v[1][i];
                break;
            case 0x5D:
                k = idx.v[2][i];
                break;
            }
            if (k == 0) {
                e[0x192] = 2;
            } else {
                e[0x192] = 0;
            }
            Vec3_Copy(e + 0x120, &pos.v[k]);
            e[0x193] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    self->state = 3;
    self->step = 0;
}

static inline void Item8010376C_Burst(ItemObject *self, ThrownItemWork *w)
{
    self->sprite.animated = 0;
    Item8010376C_SpawnPieces(self, w);
}

static inline void Item8010376C_Rebound(ItemObject *self, ThrownItemWork *w)
{
    Vec p;

    switch (self->step) {
    case 0:
        Item_PrepareHitRebound(self, &w->offset, &w->anchor, &w->timers[0]);
        self->step++;
    case 1:
        Vec3_AddNormalizedXZ(self, &w->offset, w->anchor);
        if (w->timers[0] == 0) {
            if (w->bounces) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            if (w->bounces) {
                self->step++;
            } else {
                Item8010376C_Burst(self, w);
                return;
            }
        }
        break;
    case 2:
        Vec3_Scale(0.9f, &w->offset, &w->offset);
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&p, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &p, &w->offset);
    Item_DecayVelocityScalar(self, 2.0f);
}

static inline void Item8010376C_Explode(ItemObject *self, ThrownItemWork *w)
{
    Item8010376C_Burst(self, w);
}

static inline void Item8010376C_GroundFade(ItemObject *self, ThrownItemWork *w)
{
    float gy;

    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y = self->position.y + (gy - w->u18.groundY);
        w->u18.groundY = gy;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_KartPart(ItemObject *self)
{
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float m[4][4];
    float mA[4][4];
    float mB[4][4];
    Vec scale;
    Vec jp;
    KartPartScaleKeys *key;
    float *out;
    int j;
    int k;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x5B:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5A);
            break;
        case 0x5C:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5B);
            break;
        case 0x5D:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5C);
            break;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->applyTransform = 1;
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = 0;
        w->frame = 0.0f;
        w->fx = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        if (w->fx != 0) {
            *(int *)(w->fx + 0x10) = self->kind;
        }
        self->state = 1;
        self->step = 0;
    case 1:
        Item_KartPart_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item8010376C_Rebound(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u18.groundY = 0.0f;
                w->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->u18.groundY)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item8010376C_Explode(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->anchor, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 2.0f);
            if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item8010376C_Explode(self, w);
            break;
        case 9:
            Item8010376C_GroundFade(self, w);
            break;
        case 5:
            Item8010376C_GroundFade(self, w);
            break;
        }
        break;
    case 3:
        if (w->fx != 0) {
            w->fx[0xC9] = 1;
        }
        w->fx = 0;
        if (w->fx2 != 0) {
            w->fx2[0xC9] = 1;
        }
        w->fx2 = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (w->applyTransform) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
    }
    if (self->kind == 0x5C) {
        if (self->sprite.anim != 1) {
            w->frame += 2.0f;
            if (140.0f <= w->frame) {
                w->frame -= 140.0f;
            }
        } else {
            w->frame = 0.0f;
        }
        scale = sKartPartBaseScale;
        for (j = 0; j < 3; j++) {
            key = &g_kartPartScaleKeys[j];
            out = &(&scale.x)[j];
            for (k = 0; k < 11; k++) {
                if (key->t[k] <= w->frame && w->frame <= key->t[k + 1]) {
                    *out = (w->frame - key->t[k]) * ((key->v[k + 1] - key->v[k]) / (key->t[k + 1] - key->t[k])) + key->v[k];
                    *out *= 0.7f;
                }
            }
        }
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_PerAxis(mB, mB, scale.x, scale.y, scale.z);
        Matrix4_Multiply(mA, mB, mA);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mA);
    }
    SpriteSlot_TickAnim(&self->sprite);
    switch (self->kind) {
    case 0x5B:
        JointByName_GetWorldPosition(&jp, &self->sprite, "handle_motion_4_motion_joint");
        break;
    case 0x5C:
        JointByName_GetWorldPosition(&jp, &self->sprite, "taiya_5_center_joint");
        break;
    case 0x5D:
        JointByName_GetWorldPosition(&jp, &self->sprite, "kaku_taiya_motion_motion_joint");
        break;
    }
    if (w->fx != 0) {
        if (self->kind == 0x5C) {
            *(float *)(w->fx + 0x150) = w->frame / 140.0f;
        } else {
            *(float *)(w->fx + 0x150) += 0.007142857f;
            if (1.0f < *(float *)(w->fx + 0x150)) {
                *(float *)(w->fx + 0x150) -= 1.0f;
            }
        }
        if (self->sprite.animated) {
            DrawEffect_KartWheel_TripleChildUpdate(w->fx, jp, self->scale, self->sprite.alpha);
        } else {
            DrawEffect_KartWheel_TripleChildUpdate(w->fx, jp, self->scale, 0.0f);
        }
    }
    DrawEffect_ApplyScaleAndIntensity(w->fx2, jp, self->scale, self->sprite.alpha);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

