/* DrawEffect_Cb_KartVfx_Bind4or5_Variant (0x800B5B00): short kart flash
 * (resource 4 or 5 by variant) that fades in/out over 21 frames and sits
 * slightly in front of the kart toward the camera. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

#include "game/types/CameraView.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D51D4; /* 0.2 */
extern const float lbl_806D51E8; /* 0.5 */
extern const float lbl_806D51F4; /* 0.7 */
extern const float lbl_806D51F8; /* 0.3 */
extern const float lbl_806D5204; /* 1/21 */
extern const float lbl_806D5208; /* 0.8 */
extern const float lbl_806D520C; /* 1.6 */
extern const float lbl_806D5210; /* -10.0 */
extern const float lbl_806D5214; /* 4.0 */
extern CameraView lbl_805DF3D0;
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern float KartFxParam_GetConst1p5(void *kart);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

void DrawEffect_Cb_KartVfx_Bind4or5_Variant(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        switch (self->variant) {
        case 0:
            VfxSlot_BindResourceEx(&self->slot, 4, 0);
            break;
        case 1:
            VfxSlot_BindResourceEx(&self->slot, 5, 0);
            break;
        }
        self->param[0] = lbl_806D51C0;
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->param[0] += lbl_806D5204;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    if (self->param[0] < lbl_806D51C8) {
        self->slot.alpha = self->param[0] / lbl_806D51C8;
    } else if (lbl_806D51F4 < self->param[0]) {
        self->slot.alpha = (1.0f - self->param[0]) / lbl_806D51F8;
    } else {
        self->slot.alpha = 1.0f;
    }
    if (self->variant == 0) {
        self->slot.alpha *= lbl_806D51E8;
    }
    self->scale = lbl_806D5208 * KartFxParam_GetConst1p5(self->driver);
    if (self->variant == 0) {
        VfxSlot_SetScaleUniform(&self->slot, self->scale);
    } else {
        VfxSlot_SetScaleVec3(&self->slot, self->scale * (1.0f - lbl_806D51E8 * self->param[0]),
                             self->scale * (lbl_806D520C * self->param[0] + lbl_806D51D4), self->scale);
    }
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(self->driver));
    {
        Vec d;
        Vec3_Subtract_DestFirst(&d, &self->pos, &lbl_805DF3D0.eye);
        Vec3_Scale(&d, &d, lbl_806D5210 * (self->scale * (1.0f / Vec3_Magnitude_Wrapper(&d))));
        Vec3_Add_DestFirst(&self->pos, &self->pos, &d);
    }
    self->pos.y -= lbl_806D5214;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
}
