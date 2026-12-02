/* DrawEffect_Cb_KartImpactRing_Tick (0x800C8F3C): impact ring (resource
 * 0x4A) that follows the kart at a fixed offset, spins, grows and fades out
 * once its 20-frame timer runs down. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D555C; /* 0.0 */
extern const float lbl_806D5560; /* 0.2 */
extern const float lbl_806D5574; /* deg->rad */
extern const float lbl_806D5584; /* 1.0 */
extern const float lbl_806D5594; /* -180.0 */
extern const float lbl_806D5598; /* 180.0 */
extern const float lbl_806D55A0; /* 0.05 */
extern const float lbl_806D55A8; /* 10.0 */
extern const float lbl_806D55B4; /* 0.1 */
extern const float lbl_806D55DC; /* 0.7 */
extern const float lbl_806D55F8; /* 0.8 */
extern const float lbl_806D5608; /* 1.3 */
extern const float lbl_806D560C; /* -10.0 */
extern const float lbl_806D5628; /* 0.6 */

void DrawEffect_Cb_KartImpactRing_Tick(DrawEffect *self)
{
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(self->driver));
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x4A, 0);
        Vec3_Subtract_DestFirst(&self->offset, &self->pos, &kartPos);
        self->param[0] = lbl_806D5560;
        self->param[1] = lbl_806D55F8 * Rand_RangeFloat(lbl_806D55DC, lbl_806D5608);
        self->param[2] = lbl_806D5584;
        self->param[3] = lbl_806D5628 * Rand_RangeFloat(lbl_806D5628, lbl_806D5584);
        self->rot.z = lbl_806D5574 * Rand_RangeFloat(lbl_806D5594, lbl_806D5598);
        self->param[4] = lbl_806D5574 * Rand_RangeFloat(lbl_806D560C, lbl_806D55A8);
        self->timers[0] = 20;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[2] -= lbl_806D55B4;
        if (self->param[2] < lbl_806D555C) {
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &kartPos, &self->offset);
    self->param[0] += lbl_806D55A0;
    self->scale = self->param[0] * self->param[1];
    self->slot.alpha = self->param[2] * self->param[3];
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[4]);
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(&self->slot, self->rot.z);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
