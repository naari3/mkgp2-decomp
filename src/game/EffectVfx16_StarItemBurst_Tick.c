#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D5230; /* -1.0 */
extern const float lbl_806D5308; /* 12.0 */

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation(float dst[4][4], float src[4][4], float x, float y, float z);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

static inline int VfxSlot_GetDoneFlag(DrawEffect *self)
{
    return self->slot.animDone;
}

void EffectVfx16_StarItemBurst_Tick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x10);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D51C4;
        self->scale = lbl_806D51C4;
        self->offset.x = Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
        self->offset.y = lbl_806D51C0;
        self->offset.z = lbl_806D51C0;
        self->state++;
        break;
    case 1:
        break;
    }
    if (VfxSlot_GetDoneFlag(self) == 1) {
        DrawEffect_Free(self);
        return;
    }
    if (self->driver != 0) {
        float x;
        float y;
        float z;

        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        x = lbl_806D51CC * self->offset.x;
        y = self->offset.y;
        z = self->offset.z - lbl_806D5308;
        Matrix4_Identity(local);
        Matrix4_PreMultiplyTranslation(local, local, x, y, z);
        Matrix4_Multiply(root, local, root);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
