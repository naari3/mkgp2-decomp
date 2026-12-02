/* EffectVfx82_FieldItemDropPuff_Tick (0x800C2F48): resource 0x82 puff left
 * where a field item drops. Grows to 2x while drifting down, holds for 120
 * frames, then fades out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5400; /* 0.0 */
extern const float lbl_806D5414; /* 0.05 */
extern const float lbl_806D5418; /* -0.05 */
extern const float lbl_806D5424; /* 1.0 */
extern const float lbl_806D5444; /* 0.99 */
extern const float lbl_806D5448; /* 0.2 */

void EffectVfx82_FieldItemDropPuff_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x82);
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D5424;
        self->scale = lbl_806D5400;
        self->state++;
    case 1:
        self->vel.y += lbl_806D5418;
        self->vel.x *= lbl_806D5444;
        self->vel.z *= lbl_806D5444;
        self->scale += lbl_806D5448;
        if (2.0f < self->scale) {
            self->scale = 2.0f;
            self->timers[0] = 0x78;
            self->state++;
        }
        break;
    case 2:
        if (self->timers[0] == 0) {
            self->state++;
        }
        break;
    case 3:
        self->slot.alpha -= lbl_806D5414;
        if (self->slot.alpha < lbl_806D5400) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
