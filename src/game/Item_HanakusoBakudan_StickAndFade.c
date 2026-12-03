#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float *dst, void *src);
extern void Mtx44_Inverse_GaussJordan(float *dst, float *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Vec3_HorizontalMagnitude(void *v);
extern void Vec3_ScaleXZ(void *dst, void *src, float s);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *obj);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern const float lbl_806D68C4;
extern const float lbl_806D68C8;
extern const float lbl_806D68C0;
extern const float lbl_806D68CC;
extern const float lbl_806D68D0;

void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub)
{
    float m1[16];
    float inv[16];
    float m[16];
    Vec pos;

    switch (self->step) {
    case 0:
        sub->timers[0] = 10;
        if (sub->target) {
            Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
            Mtx_TransposeToMtx44(m1, KartDriver_GetKartRootMtx(sub->target));
            Mtx44_Inverse_GaussJordan(inv, m1);
            Mtx44_TransformVec3(&sub->anchor, inv, self->position);
            Vec3_ScaleXZ(&sub->anchor, &sub->anchor, lbl_806D68C8 * (lbl_806D68C4 / Vec3_HorizontalMagnitude(&sub->anchor)));
            GetSpawnPosition(&self->velocity, lbl_806D68C0, lbl_806D68C0, lbl_806D68C0);
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D68CC;
        if (self->sprite.alpha < lbl_806D68C0) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (sub->target == 0) {
        if (self->mode == 4 || self->mode == 9) {
            self->velocity.y += lbl_806D68D0;
        }
    } else {
        if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
        Mtx44_TransformVec3(&self->position, m, sub->anchor);
    }
    Item_DecayVelocityScalar(self, lbl_806D68C4);
}
