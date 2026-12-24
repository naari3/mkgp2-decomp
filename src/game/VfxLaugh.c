#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }
#define VfxSlot_SetPositionFromVec VfxSlot_SetPositionFromVec_ByValue


void VfxLaugh_Tick(DrawEffect *self, const Vec *pos, signed char visible, float scale, float alpha)
{
    if (self != 0 && self->state) {
        self->slot.visible = visible;
        if (self->slot.visible) {
            int frames[3] = { 0, 1, 2 };
            float angles[3] = { -0.5235987f, 0.0f, 0.0f };
            unsigned char shown[3] = { 1, 1, 0 };
            signed char k;

            self->flags[0]++;
            if (self->flags[0] >= 15) {
                self->flags[0] = 0;
            }
            k = frames[self->flags[0] / 5];
            Vec3_Copy(&self->pos, pos);
            self->rot.z = angles[k];
            self->scale = scale;
            self->slot.alpha = alpha;
            VfxSlot_SetPositionFromVec(&self->slot, self->pos);
            VfxSlot_SetRotationZ(self->rot.z, &self->slot);
            VfxSlot_SetScaleUniform(self->scale, &self->slot);
            self->slot.visible = shown[k];
        } else {
            self->flags[0] = 0;
        }
    }
}

void VfxLaughInner_Tick(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 0x56, 0);
        self->slot.visible = 1;
        self->flags[0] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}
