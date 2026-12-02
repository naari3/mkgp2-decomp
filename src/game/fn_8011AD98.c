#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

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
extern float Vec3_ToYaw(void *v);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec3_Copy(void *dst, void *src);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *target);
extern unsigned char *DrawEffect_SpawnDirect(void *fn);
extern void Effect_ExplosionPiece_Update(void);
extern float Rand_RangeFloat(float lo, float hi);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern Vec lbl_80332508;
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

static inline void ApplyKartTransform(ItemObject *self, unsigned char *sub)
{
    float m2[4][4];
    Mtx_TransposeToMtx44(m2, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
    Mtx44_TransformVec3(&self->position, m2, *(Vec *)(sub + 0x34));
}

void fn_8011AD98(ItemObject *self, unsigned char *sub)
{
    Vec tgt = lbl_80332508;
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
        *(float *)(sub + 0x14) = 0.0f;
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(*(void **)(sub + 0x9C)));
        Mtx44_Inverse_GaussJordan(m, m);
        Mtx44_TransformVec3(sub + 0x34, m, self->position);
        self->step++;
    case 1:
        *(float *)(sub + 0x14) += 0.1f;
        l1 = Item_sqrtf(*(float *)(sub + 0x34) * *(float *)(sub + 0x34) + *(float *)(sub + 0x3C) * *(float *)(sub + 0x3C));
        l2 = Item_sqrtf(tgt.x * tgt.x + tgt.z * tgt.z);
        s = l2 * *(float *)(sub + 0x14) + l1 * (1.0f - *(float *)(sub + 0x14));
        *(float *)(sub + 0x34) = s * (*(float *)(sub + 0x34) / l1);
        *(float *)(sub + 0x3C) = s * (*(float *)(sub + 0x3C) / l1);
        yaw = Vec3_ToYaw(sub + 0x34);
        yaw2 = Vec3_ToYaw(&tgt);
        Vec2_RotateY(sub + 0x34, sub + 0x34,
                     (yaw2 * *(float *)(sub + 0x14) + yaw * (1.0f - *(float *)(sub + 0x14))) - yaw);
        *(float *)(sub + 0x38) = tgt.y * *(float *)(sub + 0x14) + *(float *)(sub + 0x38) * (1.0f - *(float *)(sub + 0x14));
        if (1.0f < *(float *)(sub + 0x14)) {
            *(float *)(sub + 0x14) = 1.0f;
            Vec3_Copy(sub + 0x34, &tgt);
            *(unsigned int *)(sub + 0x4) = 20;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 9, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 5.0f);
            self->step++;
        }
        break;
    case 2:
        if (*(unsigned int *)(sub + 0x4) == 0) {
            *(unsigned int *)(sub + 0x4) = 5;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            self->step++;
        }
        break;
    case 3:
        *(float *)(sub + 0x3C) = *(float *)(sub + 0x3C) - 2.0f;
        *(float *)(sub + 0x38) = *(float *)(sub + 0x38) - 1.0f;
        if (*(unsigned int *)(sub + 0x4) == 0) {
            ItemHit_Dispatch(self, 0, &self->position, *(void **)(sub + 0x9C));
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
                    *(int *)(e + 0x11C) = *(int *)(sub + 0x9C);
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
    if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x9C))) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    ApplyKartTransform(self, sub);
    Item_DecayVelocityScalar(self, 1.5f);
}
