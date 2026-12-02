#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D5304; /* 1.6 */
extern const float lbl_806D5368; /* 1.8 */
extern const float lbl_806D536C; /* 0.12 */

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float dst[4][4], float src[4][4], float s);
extern void Matrix4_PreMultiplyTranslation(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

void EffectVfx86_BoostRingCenter_Tick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = lbl_806D51C4;
        self->param[0] = Rand_RangeFloat(lbl_806D5304, lbl_806D5368);
        self->param[1] = lbl_806D51C4;
        self->param[2] = Rand_RangeFloat(lbl_806D51C8, lbl_806D536C);
        self->state++;
        break;
    case 1:
        break;
    }
    self->slot.alpha -= lbl_806D51C8;
    if (self->slot.alpha < lbl_806D51C0) {
        DrawEffect_Free(self);
        return;
    }
    self->param[1] += self->param[2];
    self->scale = self->param[0] * self->param[1];
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Matrix4_Identity(local);
    Mtx44_Scale_Uniform(local, local, self->scale);
    Matrix4_PreMultiplyTranslation(local, local, lbl_806D51C0, lbl_806D51BC, lbl_806D51C0);
    Matrix4_Multiply(root, local, root);
    DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
