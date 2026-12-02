#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5658; /* 1.0 */
extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D5674; /* 1.5 */
extern const float lbl_806D56A4; /* 0.5 */
extern const float lbl_806D56B0; /* 0.2 */
extern const float lbl_806D56E4; /* 0.09 */

extern int Rand_RangeIntMax(int max);

void DrawEffect_SparkDescend_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(0x10) % 2) {
            VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
        }
        self->slot.alpha = lbl_806D5658;
        self->param[0] = Rand_RangeFloat(lbl_806D56A4, lbl_806D5674);
        self->param[1] = lbl_806D5658;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->vel.y -= lbl_806D56E4;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56B0;
            if (self->slot.alpha < lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
