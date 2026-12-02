/* DrawEffect_Cb_KartTrail_Bind3E (0x800B6C24): scrolling trail (resource
 * 0x3E) on kart joint 15. It fades in while the driver's item-effect flag
 * 0x02000000 is set and fades out otherwise. It is pulled 10 units towards
 * the camera. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51D8; /* 0.05 */
extern const float lbl_806D5200; /* 10.0 */
extern const float lbl_806D5238; /* -1/30 */
extern unsigned char lbl_805DF3D0[];
extern void VfxSlot_SetUVScroll(void *slot, float u, float v);
extern float KartCharacterParam_GetFxSizeFactor(void *driver);

void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *self)
{
    Vec d;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x3E, 0);
        VfxSlot_SetUVScroll(&self->slot, lbl_806D51C0, lbl_806D5238);
        self->scale = lbl_806D51C4;
        self->slot.alpha = lbl_806D51C0;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->driver->itemBus->mask & 0x02000000ULL) {
        self->slot.alpha += lbl_806D51D8;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= lbl_806D51D8;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }

    self->scale = lbl_806D51BC * KartCharacterParam_GetFxSizeFactor(self->driver);
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 0xF));
    Vec3_Subtract_DestFirst(&d, (Vec *)(lbl_805DF3D0 + 0x80), &self->pos);
    Vec3_Scale(&d, &d, lbl_806D5200 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&d)));
    Vec3_Add_DestFirst(&self->pos, &self->pos, &d);

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
}
