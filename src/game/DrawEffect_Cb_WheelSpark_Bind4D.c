/* DrawEffect_Cb_WheelSpark_Bind4D (0x800B75B8): wheel spark (resource 0x4D)
 * shot out behind a rear wheel joint (2 or 3 by variant) in kart space,
 * with a little random drift; it sinks and fades out after 10 frames.
 *
 * The local `joints` initializer is the TU's own .sdata2 at 0x806D51B4
 * (4 mod 8: SDATA2_ALIGN4_TUS), and the 0.0f literal is redirected to the
 * shared pool's lbl_806D51C0 by postprocess_sdata2.py, with its stray 4 bytes
 * trimmed by postprocess_sdata2_trim.py. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51D4; /* 0.2 */
extern const float lbl_806D51E8; /* 0.5 */
extern const float lbl_806D51EC; /* 0.6 */
extern const float lbl_806D5200; /* 10.0 */
extern const float lbl_806D5208; /* 0.8 */
extern const float lbl_806D5210; /* -10.0 */
extern const float lbl_806D521C; /* deg->rad */
extern const float lbl_806D5224; /* 180.0 */
extern const float lbl_806D5228; /* 1.2 */
extern const float lbl_806D5244; /* 0.25 */
extern const float lbl_806D5248; /* 1.5 */
extern const float lbl_806D524C; /* -50.0 */
extern const float lbl_806D5250; /* -45.0 */
extern const float lbl_806D5254; /* -2.0 */
extern const float lbl_806D5258; /* 0.07 */
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

static inline void SetPosV(void *slot, Vec v) { VfxSlot_SetPositionFromVec(slot, &v); }

void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *self)
{
    float m[4][4];
    Vec origin;
    Vec wheel;
    Vec dir;

    switch (self->state) {
    case 0: {

        VfxSlot_BindResourceEx(&self->slot, 0x4D, 0);
        self->param[0] = lbl_806D51C4;
        self->param[1] = lbl_806D5244 * Rand_RangeFloat(lbl_806D51E8, lbl_806D5248);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, lbl_806D51EC * Rand_RangeFloat(lbl_806D5208, lbl_806D5228));
        Vec2_RotateX(&self->vel, &self->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D524C, lbl_806D5250));
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D521C * (lbl_806D5224 + Rand_RangeFloat(lbl_806D5210, lbl_806D5200)));
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
        dir = self->vel;
        Mtx44_TransformVec3(&self->vel, m, dir);
        Mtx44_GetTranslation_ColMajor(&origin, m);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->offset.x = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->offset.y = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->offset.z = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->timers[0] = 10;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[0] -= lbl_806D51D4;
        if (self->param[0] < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= lbl_806D5258;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    {
        int joints[2] = {2, 3};
        Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(self->driver, joints[self->variant]));
        Vec3_Add_DestFirst(&self->pos, &wheel, &self->offset);
    }
    self->scale = self->param[0] * self->param[1];
    SetPosV(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
