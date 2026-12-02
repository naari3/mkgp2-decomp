/* Update the child effect fade, position, scale and visibility. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

void VfxEffect_UpdateChildVisScale_Helper(DrawEffect *self, const Vec *position,
                                        float scale, float alpha)
{
    if (self != 0) {
        if (self->flags[0] != 0) {
            self->param[0] += 0.05f;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
        } else {
            self->param[0] -= 0.1f;
            if (self->param[0] < 0.0f) {
                self->param[0] = 0.0f;
            }
        }
        Vec3_Copy(&self->pos, position);
        {
            Vec pos = self->pos;
            VfxSlot_SetPositionFromVec(&self->slot, &pos);
        }
        self->scale = scale;
        VfxSlot_SetScaleVec3(&self->slot, 2.0f * self->scale,
                            2.2f * self->scale, self->scale);
        self->slot.alpha = self->param[0] * alpha;
        self->slot.visible = 1;
    }
}
