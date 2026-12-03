/* ItemObject_Tick_Dispatch16To1d (0x800E246C): handheld item kinds
 * 0x16..0x1D held by the character until the release flag is set. Kind
 * 0x19 pulses its scale along per-axis keyframe curves, kind 0x1B keeps a
 * second sprite nudged toward the camera, kind 0x1C flickers, and the
 * others drive a child effect from a named joint. */
#include "game/types/ItemObject.h"
#include "game/types/HeldPropWork.h"
#include "game/types/Vec.h"

typedef struct PulseKey {
    float t[9];
    float v[9];
} PulseKey;

typedef struct {
    PulseKey axis[3];
} PulseTable;

extern const char ItemObject_Tick_rodata_8032E060[];
#include "game/types/CameraView.h"
extern CameraView lbl_805DF3D0;
extern void ItemObject_NullTick(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void SpriteSlot_SetTranslateDxDy(void *slot, float dx, float dy);
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_SparkSprayCompound_Init(unsigned char *self);
extern void Effect_BindRes25_Init(unsigned char *self);
extern void CoinJumpFx_SpawnSlots(unsigned char *self);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
#ifdef __MWERKS__
extern void Effect_TwoChildPlace_AndForward_E4(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildPlace_AndForward_E4(unsigned char *, Vec *, float, float);
static inline void Effect_TwoChildPlace_AndForward_E4_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_TwoChildPlace_AndForward_E4(e, &pos, scale, alpha); }
#define Effect_TwoChildPlace_AndForward_E4 Effect_TwoChildPlace_AndForward_E4_ByValue
#endif
#ifdef __MWERKS__
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_BuildYawPitchScaleMtx_48(unsigned char *, Vec *, float, float);
static inline void Effect_BuildYawPitchScaleMtx_48_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { Effect_BuildYawPitchScaleMtx_48(e, &pos, scale, alpha); }
#define Effect_BuildYawPitchScaleMtx_48 Effect_BuildYawPitchScaleMtx_48_ByValue
#endif
#ifdef __MWERKS__
extern void CoinJumpFx_UpdateParticleGrid(unsigned char *e, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void CoinJumpFx_UpdateParticleGrid(unsigned char *, Vec *, float, float);
static inline void CoinJumpFx_UpdateParticleGrid_ByValue(unsigned char *e, Vec pos, float scale, float alpha) { CoinJumpFx_UpdateParticleGrid(e, &pos, scale, alpha); }
#define CoinJumpFx_UpdateParticleGrid CoinJumpFx_UpdateParticleGrid_ByValue
#endif
extern void Mtx_Copy(void *dst, const void *src);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Vec3_Scale(float s, Vec *out, const Vec *in);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double x);


static inline float sinf(float x)
{
    return sin(x);
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_Dispatch16To1d(ItemObject *self)
{
    HeldPropWork *w = (HeldPropWork *)self->work;
    PulseTable tbl;
    float m[4][4];
    float sm[4][4];
    float tm[4][4];
    Vec s;
    Vec v;
    Vec v2;
    Vec v3;
    Vec d;
    const char *names = ItemObject_Tick_rodata_8032E060;
    PulseKey *k;
    float *out;
    int i;
    int j;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x16:
            SpriteSlot_InitNonLoop(&self->sprite, 0x16);
            break;
        case 0x17:
            SpriteSlot_InitNonLoop(&self->sprite, 0x17);
            break;
        case 0x18:
            SpriteSlot_InitNonLoop(&self->sprite, 0x18);
            break;
        case 0x19:
            SpriteSlot_InitNonLoop(&self->sprite, 0x19);
            break;
        case 0x1A:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1A);
            break;
        case 0x1B:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1B);
            break;
        case 0x1C:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1C);
            break;
        case 0x1D:
            SpriteSlot_InitNonLoop(&self->sprite, 0x1D);
            break;
        }
        self->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->sprite.alpha = 0.0f;
        w->u14.fade = 0.0f;
        w->phase = 0.0f;
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, 12));
        switch (self->kind) {
        case 0x16:
            w->fx = DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Init);
            break;
        case 0x17:
            break;
        case 0x18:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
            w->fx = DrawEffect_SpawnDirect(Effect_BindRes25_Init);
            break;
        case 0x19:
            break;
        case 0x1A:
            w->fx = DrawEffect_SpawnDirect(CoinJumpFx_SpawnSlots);
            break;
        case 0x1B:
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x544, 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, names + 0x558, 0x10, 1);
            w->child = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (w->child != 0) {
                SpriteSlot_InitNonLoop(&w->child->sprite, 0x1B);
                SpriteSlot_SetTranslateDxDy(&w->child->sprite, 0.0f, -0.008333334f);
                SpriteSlot_SetJointVisibilityByName(&w->child->sprite, names + 0x544, 0x10, 1);
                SpriteSlot_SetJointVisibilityByName(&w->child->sprite, names + 0x558, 0x10, 0);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&w->child->sprite, 1);
            }
            break;
        }
        w->timers[0] = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        break;
    }

    if (w->release) {
        SpriteSlot_Container_Free(w->child);
        w->child = 0;
        if (w->fx != 0) {
            *(signed char *)(w->fx + 0xC9) = 1;
        }
        w->fx = 0;
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    if (self->kind == 0x16) {
        GabyouItem_BuildLocalTransformFromHandJoint(1.0f, 2.8797927f, 1.0f, self, 0);
    } else {
        GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.0f, self, 0);
    }
    if (self->kind == 0x19) {
        tbl = *(const PulseTable *)(names + 0x3FC);
        k = tbl.axis;
        out = &s.x;
        for (i = 0; i < 3; i++) {
            if (w->phase <= k->t[0]) {
                *out = k->v[1];
            } else if (k->t[8] <= w->phase) {
                *out = k->v[8];
            } else {
                for (j = 0; j < 8; j++) {
                    if (k->t[j] <= w->phase && w->phase < k->t[j + 1]) {
                        *out = (w->phase - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) + k->v[j];
                    }
                }
            }
            *out = 0.5f * *out + 0.5f;
            k++;
            out++;
        }
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Matrix4_Identity(sm);
        Mtx44_Scale_PerAxis(sm, sm, s.x, s.y, s.z);
        Matrix4_Multiply(m, sm, m);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
        w->phase += 1.0f;
        if (101.0f <= w->phase) {
            w->phase = 101.0f;
        }
    }
    SpriteSlot_TickAnim(&self->sprite);
    w->u14.fade += 0.1f;
    if (1.0f < w->u14.fade) {
        w->u14.fade = 1.0f;
    }
    self->sprite.alpha = w->u14.fade;
    if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    switch (self->kind) {
    case 0x16:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v, &self->sprite, names + 0x574);
            if (self->sprite.animated) {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                Effect_TwoChildPlace_AndForward_E4(w->fx, v, 2.0f * self->scale, 0.0f);
            }
        }
        break;
    case 0x18:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v2, &self->sprite, names + 0x58C);
            if (self->sprite.animated) {
                Effect_BuildYawPitchScaleMtx_48(w->fx, v2, 2.5f * self->scale, self->sprite.alpha);
            } else {
                Effect_BuildYawPitchScaleMtx_48(w->fx, v2, 2.5f * self->scale, 0.0f);
            }
        }
        break;
    case 0x1A:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v3, &self->sprite, names + 0x5A0);
            if (self->sprite.animated) {
                CoinJumpFx_UpdateParticleGrid(w->fx, v3, 0.7f * self->scale, self->sprite.alpha);
            } else {
                CoinJumpFx_UpdateParticleGrid(w->fx, v3, 0.7f * self->scale, 0.0f);
            }
        }
        break;
    case 0x1B:
        if (w->child != 0) {
            Mtx_Copy(w->child->sprite.matrix, self->sprite.matrix);
            Vec3_Copy(&w->child->position, &self->position);
            Vec3_Copy(&w->child->rotation, &self->rotation);
            w->child->scale = self->scale;
            if (self->sprite.animated) {
                w->child->sprite.alpha = self->sprite.alpha;
            } else {
                w->child->sprite.alpha = 0.0f;
            }
            Vec3_Subtract_DestFirst(&d, (Vec *)(&lbl_805DF3D0.eye), &w->child->position);
            Vec3_Scale(0.1f * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
            Mtx_TransposeToMtx44(tm, w->child->sprite.matrix);
            Mtx44_Translate(tm, tm, d);
            DbgScene_CopyMatrix3x4Transpose(w->child->sprite.matrix, tm);
        }
        if (w->timers[0] == 0) {
            w->timers[0] = 60;
        }
        break;
    case 0x1C:
        w->phase = BuildOrientationFromYaw(0.034906577f + w->phase);
        self->sprite.alpha *= 0.2f * sinf(w->phase) + 0.6f;
        break;
    }
    Timer_Tick((unsigned int *)(&w->timers[0]));
    Timer_Tick((unsigned int *)(&w->timers[1]));
    Timer_Tick((unsigned int *)(&w->timers[2]));
    Timer_Tick((unsigned int *)(&w->timers[3]));
}
