/* DrawEffect_Cb_KartFlatBurst_Tick (0x800CA2C4): flat burst plane
 * (resource 0x12) with a random roll. It fades in over 15 frames, then
 * keeps growing and fades out once its timer runs down. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5658; /* 1.0 */
extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D5660; /* deg->rad */
extern const float lbl_806D5664; /* -180.0 */
extern const float lbl_806D5668; /* 180.0 */
extern const float lbl_806D5674; /* 1.5 */
extern const float lbl_806D56A0; /* 0.01 */
extern const float lbl_806D56A4; /* 0.5 */
extern const float lbl_806D56C4; /* 1/15 */
extern const float lbl_806D56C8; /* 8.0 */
extern const float lbl_806D56CC; /* 2.0 */
extern const float lbl_806D56D0; /* 3.0 */
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

void DrawEffect_Cb_KartFlatBurst_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x12, 0);
        GetSpawnPosition(&self->slot.color, lbl_806D5658, lbl_806D5658, lbl_806D5658);
        self->param[0] = Rand_RangeFloat(lbl_806D56A4, lbl_806D5674);
        self->param[1] = lbl_806D5658;
        self->slot.alpha = lbl_806D565C;
        self->rot.z = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->state++;
    case 1:
        self->slot.alpha += lbl_806D56C4;
        if (lbl_806D5658 <= self->slot.alpha) {
            self->timers[0] = 0;
            self->state++;
        }
        break;
    case 2:
        self->param[1] += lbl_806D56A0;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56C4;
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->scale = lbl_806D56C8 * (lbl_806D56CC * (self->param[0] * self->param[1]));
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        float w = lbl_806D56D0 * self->scale;
        VfxSlot_SetScaleVec3(&self->slot, w, self->scale, w);
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
