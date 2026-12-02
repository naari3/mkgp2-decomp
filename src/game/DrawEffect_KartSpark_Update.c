/* DrawEffect_KartSpark_Update (0x800CABEC): spark (resource 0x13/0x14, or
 * 0x84/0x85 for tier 4) trailing a tracked item at a random offset; it
 * fades once the item stops homing or its 10..40-frame timer runs out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D56F8; /* 1.0 */
extern const float lbl_806D56FC; /* 0.4 */
extern const float lbl_806D5700; /* 2.0 */
extern const float lbl_806D5704; /* 0.5 */
extern const float lbl_806D5708; /* 1.5 */
extern const float lbl_806D570C; /* -10.0 */
extern const float lbl_806D5710; /* 10.0 */
extern const float lbl_806D5714; /* -5.0 */
extern const float lbl_806D5718; /* 0.2 */
extern const float lbl_806D571C; /* 0.0 */
extern int Rand_RangeIntMax(int max);
extern int Rand_RangeInt(int lo, int hi);
extern int Item_AdvanceTrackedHomingState(void *item, Vec *offset, float k);

void DrawEffect_KartSpark_Update(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->target == 0) {
            DrawEffect_Free(self);
            return;
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            if (Rand_RangeIntMax(15) < 10) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else if (Rand_RangeIntMax(16) % 4) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        self->slot.visible = 1;
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->slot.alpha = lbl_806D56F8;
        } else {
            self->slot.alpha = lbl_806D56FC;
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->param[0] = lbl_806D5700 * Rand_RangeFloat(lbl_806D5704, lbl_806D5708);
        } else {
            self->param[0] = Rand_RangeFloat(lbl_806D5704, lbl_806D5708);
        }
        self->param[1] = lbl_806D56F8;
        self->offset.x = Rand_RangeFloat(lbl_806D570C, lbl_806D5710);
        self->offset.y = lbl_806D5714;
        self->offset.z = Rand_RangeFloat(lbl_806D570C, lbl_806D5710);
        self->timers[0] = Rand_RangeInt(10, 40);
        self->state++;
    case 1:
        break;
    }

    if (Item_AdvanceTrackedHomingState(self->target, &self->offset, lbl_806D56F8) == 1 || self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D5718;
        if (self->slot.alpha < lbl_806D571C) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->pos, V_(self->target, 0xA0), &self->offset);
    self->scale = self->param[0] * self->param[1];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
