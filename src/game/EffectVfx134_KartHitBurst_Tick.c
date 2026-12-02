/* EffectVfx134_KartHitBurst_Tick (0x800BEF18): smoke burst (resource 0x86)
 * thrown backward in kart space; it grows by a random rate while it fades
 * and is drawn through an explicit model matrix offset 5 units up. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D5304; /* 1.6 */
extern const float lbl_806D5348; /* pi */
extern const float lbl_806D5368; /* 1.8 */
extern const float lbl_806D536C; /* 0.12 */
extern void VfxSlot_BindResource(void *slot, int res);
extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int on);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyTranslation(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void EffectVfx134_KartHitBurst_Tick(DrawEffect *self)
{
    float m[4][4];
    float t[4][4];
    float kart[4][4];
    Vec origin;

    Mtx_TransposeToMtx44(kart, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        GetSpawnPosition(&self->vel, lbl_806D51C0, lbl_806D51C0, lbl_806D51C4);
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D5348);
        Mtx44_TransformVec3(&self->vel, kart, self->vel);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->slot.alpha = lbl_806D51C4;
        self->param[0] = Rand_RangeFloat(lbl_806D5304, lbl_806D5368);
        self->param[1] = lbl_806D51C4;
        self->scale = self->param[0] * self->param[1];
        self->param[2] = Rand_RangeFloat(lbl_806D51C8, lbl_806D536C);
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->state++;
    case 1:
        self->slot.alpha -= lbl_806D51C8;
        if (self->slot.alpha < lbl_806D51C0) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
        self->param[1] += self->param[2];
        self->scale = self->param[0] * self->param[1];
        Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(m, m, self->scale);
        Matrix4_PreMultiplyTranslation(m, m, lbl_806D51C0, lbl_806D51C0, lbl_806D51CC);
        Matrix4_Multiply(m, m, kart);
        Matrix4_Identity(t);
        Mtx44_Translate(t, t, self->offset);
        Matrix4_Multiply(m, m, t);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
