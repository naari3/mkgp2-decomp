/* DrawEffect_Cb_KartVfx_Bind6_YawZ (0x800B5930): one-shot kart ring
 * (resource 6) that grows, spins around the kart yaw and rises over 45
 * frames, fading in over the first 10% and out over the last 30%. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D51E8; /* 0.5 */
extern const float lbl_806D51EC; /* 0.6 */
extern const float lbl_806D51F0; /* 1/45 */
extern const float lbl_806D51F4; /* 0.7 */
extern const float lbl_806D51F8; /* 0.3 */
extern const float lbl_806D51FC; /* 16.755157 */
extern const float lbl_806D5200; /* 10.0 */
extern float KartFxParam_GetConst1p5(void *driver);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);

void DrawEffect_Cb_KartVfx_Bind6_YawZ(DrawEffect *self)
{
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 6);
        self->param[0] = 0.0f;
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    self->param[0] += 0.022222223f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    if (self->param[0] < 0.1f) {
        self->slot.alpha = self->param[0] / 0.1f;
    } else if (0.7f < self->param[0]) {
        self->slot.alpha = (1.0f - self->param[0]) / 0.3f;
    } else {
        self->slot.alpha = 1.0f;
    }

    self->scale = 0.6f * KartFxParam_GetConst1p5(self->driver);
    s = self->scale * (0.5f * self->param[0] + 1.0f);
    VfxSlot_SetScaleVec3(&self->slot, s, self->scale, s);

    self->rot.y = BuildOrientationFromYaw(
        lbl_806D51FC * self->param[0] + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(self->driver)));
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }

    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(self->driver));
    self->pos.y = (10.0f * (1.0f - self->param[0]) + 5.0f) * self->scale + self->pos.y;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
}
