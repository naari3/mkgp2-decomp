#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void GetSpawnPosition(void *out, float x, float y, float z);
extern float BuildOrientationFromYaw(float a);
extern double cos(double);
extern double sin(double);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D6C38;
extern const float lbl_806D6C34;
extern float lbl_806D6C48;
extern float lbl_806D6C4C;
extern float lbl_806D6C28;
extern float lbl_806D6C50;

void fn_80119F80(ItemObject *self, unsigned char *ctx)
{
    float m[16];
    Vec v;
    float t;

    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, lbl_806D6C38, lbl_806D6C38, lbl_806D6C38);
        *(float *)(ctx + 0x14) = lbl_806D6C38;
        *(unsigned int *)(ctx + 0x4) = 600;
        *(unsigned int *)(ctx + 0x8) = 3;
        *(unsigned int *)(ctx + 0xC) = 60;
        self->step++;
    case 1:
        break;
    }
    if (*(unsigned int *)(ctx + 0x8) == 0) {
        if (*(unsigned long long *)(*(unsigned char **)(*(unsigned char **)(ctx + 0x9C) + 0x304) + 0x10) & 0x10000ULL) {
            *(unsigned int *)(ctx + 0x4) = 0;
        }
    }
    if (*(unsigned int *)(ctx + 0xC) == 0) {
        if (!(*(unsigned long long *)(*(unsigned char **)(*(unsigned char **)(ctx + 0x9C) + 0x304) + 0x10) & 0x20000000000000ULL)) {
            *(unsigned int *)(ctx + 0x4) = 0;
        }
    }
    if (*(unsigned int *)(ctx + 0x4) == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D6C34;
        if (self->sprite.alpha < lbl_806D6C38) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    *(float *)(ctx + 0x14) = BuildOrientationFromYaw(lbl_806D6C48 + *(float *)(ctx + 0x14));
    v.x = lbl_806D6C4C * (float)cos(*(float *)(ctx + 0x14));
    t = sin(lbl_806D6C28 * *(float *)(ctx + 0x14));
    v.y = lbl_806D6C50 * t + lbl_806D6C50;
    v.z = lbl_806D6C4C * (float)sin(*(float *)(ctx + 0x14));
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(*(void **)(ctx + 0x9C)));
    Mtx44_TransformVec3(&self->position, m, v);
    Item_DecayVelocityScalar(self, lbl_806D6C28);
}
