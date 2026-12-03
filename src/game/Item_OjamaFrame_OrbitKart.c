#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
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

void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub)
{
    float m[16];
    Vec v;
    float t;

    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, lbl_806D6C38, lbl_806D6C38, lbl_806D6C38);
        sub->u14.f = lbl_806D6C38;
        sub->timers[0] = 600;
        sub->timers[1] = 3;
        sub->timers[2] = 60;
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[1] == 0) {
        if (sub->target->itemBus->mask & 0x10000ULL) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[2] == 0) {
        if (!(sub->target->itemBus->mask & 0x20000000000000ULL)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D6C34;
        if (self->sprite.alpha < lbl_806D6C38) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    sub->u14.f = BuildOrientationFromYaw(lbl_806D6C48 + sub->u14.f);
    v.x = lbl_806D6C4C * (float)cos(sub->u14.f);
    t = sin(lbl_806D6C28 * sub->u14.f);
    v.y = lbl_806D6C50 * t + lbl_806D6C50;
    v.z = lbl_806D6C4C * (float)sin(sub->u14.f);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
    Mtx44_TransformVec3(&self->position, m, v);
    Item_DecayVelocityScalar(self, lbl_806D6C28);
}
