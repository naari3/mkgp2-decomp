#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void Effect_KartOrbitSpark_Update(void);
extern unsigned char *DrawEffect_SpawnDirect(void (*fn)(void));
extern void Vec3_Copy(void *dst, void *src);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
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
extern float Mtx44_GetYawOfPosZ(float *m);
extern float BuildOrientationFromYaw(float a);
extern const float lbl_806D69A8;
extern const float lbl_806D69AC;
extern const float lbl_806D69B0;
extern float lbl_806CF3F4;
extern float lbl_806CF3F8;
extern const float lbl_806D69B4;
extern float lbl_806CF3FC;
extern const float lbl_806D69B8;

void Item_SuperStar_OrbitKart(ItemObject *self, ItemWorkCommon *sub)
{
    float m[16];
    Vec v;
    unsigned char *e;

    switch (self->step) {
    case 0:
        sub->u14.f = lbl_806D69A8;
        sub->u18.f = lbl_806D69A8;
        sub->timers[0] = 0;
        self->step++;
    case 1:
        sub->u18.f += lbl_806D69AC;
        if (lbl_806D69B0 < sub->u18.f) {
            sub->u18.f = lbl_806D69A8;
            sub->u1C.f = lbl_806D69A8;
            self->step++;
        }
        break;
    case 2:
        sub->u1C.f += lbl_806CF3F4;
        sub->u14.f += sub->u1C.f;
        if (lbl_806CF3F8 < sub->u18.f) {
            self->sprite.alpha = self->sprite.alpha - lbl_806D69B4;
            if (self->sprite.alpha < lbl_806D69A8) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }
    if (sub->timers[0] == 0) {
        e = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (e) {
            Vec3_Copy(e + 0x8C, &self->position);
            *(void **)(e + 0x11C) = sub->driver;
        }
        sub->timers[0] = 5;
    }
    Item_DecayVelocityScalar(self, lbl_806CF3FC);
    if (sub->driver) {
        Vec3_Copy(&v, &sub->anchor);
        v.y += sub->u14.f;
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->driver));
        Mtx44_TransformVec3(&self->position, m, v);
        self->rotation.y = BuildOrientationFromYaw(sub->u18.f + (lbl_806D69B8 + Mtx44_GetYawOfPosZ(m)));
    }
}
