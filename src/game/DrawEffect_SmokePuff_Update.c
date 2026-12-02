#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5658; /* 1.0 */
extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D56B0; /* 0.2 */
extern const float lbl_806D56E0; /* 0.1 */

void DrawEffect_SmokePuff_Update(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        self->slot.alpha = lbl_806D5658;
        self->scale = lbl_806D56B0;
        self->timers[0] = 0xA;
        self->state++;
    case 1:
        self->scale += lbl_806D56E0;
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D56E0;
            if (self->slot.alpha < lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
