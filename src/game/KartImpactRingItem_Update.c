/* KartImpactRingItem_Update (0x800F38F8): impact-ring item that rides on
 * the kart's joint 16. It grows over 20 frames, drives a bound ring effect
 * and pushes hits to drivers within its radius until its timer expires. */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectAccess.h"

extern const float lbl_806D60B0; /* 0.0 */
extern const float lbl_806D60B4; /* 0.05 */
extern const float lbl_806D60B8; /* 1.0 */
extern const float lbl_806D60BC; /* 5.0 */
extern const float lbl_806D60C0; /* 4.0 */
extern const float lbl_806D60C4; /* 9.0 */
extern const float lbl_806D60C8; /* 75.0 */
extern void DrawEffect_Cb_KartVfx4B_StubInit(unsigned char *e);
extern void Matrix4_Copy(void *dst, void *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, void *m, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, void *, Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, void *m, Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx44_GetTranslation_ColMajor(Vec *out, void *m);
extern void DrawEffect_KartImpactRing_SpawnFromVfx(void *e, float m[3][4]);
extern void Item_PropagateHitToDriversInRadius(ItemObject *self, void *kart);
extern void SpriteSlot_Container_Free(ItemObject *self);

void KartImpactRingItem_Update(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    switch (self->state) {
    case 0:
        self->sprite.cls = 0x9B;
        w->u14.f = 0.0f;
        w->timers[0] = 1800;
        w->fx = (unsigned char *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx4B_StubInit);
        if (w->fx != 0) {
            *(void **)(w->fx + 0x11C) = w->driver;
        }
        self->state = 1;
        self->step = 0;
    case 1: {
        float m[4][4];
        float m34[3][4];

        Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(w->driver, 0x10));
        Matrix4_Copy(w->mtx, m);
        w->u14.f += lbl_806D60B4;
        if (1.0f < w->u14.f) {
            w->u14.f = 1.0f;
        }
        self->scale = lbl_806D60BC * (lbl_806D60C0 * (lbl_806D60C4 * w->u14.f));
        GetSpawnPosition(&self->position, 0.0f, 0.0f, lbl_806D60C8);
        Vec3_Scale(w->u14.f, &self->position, &self->position);
        Mtx44_TransformVec3(&self->position, w->mtx, self->position);
        Mtx44_GetTranslation_ColMajor(&w->anchor, w->mtx);
        DbgScene_CopyMatrix3x4Transpose(m34, w->mtx);
        DrawEffect_KartImpactRing_SpawnFromVfx(w->fx, m34);
        Item_PropagateHitToDriversInRadius(self, w->driver);
        if (w->launch) {
            w->timers[0] = 0;
        }
        if (w->timers[0] == 0) {
            self->state = 3;
            self->step = 0;
        }
        break;
    }
    case 3:
        DrawEffect_Free(w->fx);
        w->fx = 0;
        SpriteSlot_Container_Free(self);
        return;
    }
    if (w->timers[0] != 0) w->timers[0]--;
    if (w->timers[1] != 0) w->timers[1]--;
    if (w->timers[2] != 0) w->timers[2]--;
    if (w->timers[3] != 0) w->timers[3]--;
}
