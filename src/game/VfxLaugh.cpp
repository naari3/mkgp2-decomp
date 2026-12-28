#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/DrawEffect.h"
#include "game/VfxSlot.h"
#include "game/VfxLaugh.h"


extern "C" void VfxLaugh_Tick(struct DrawEffect *self, Vec pos, unsigned char visible, float scale, float alpha)
{
    if (self != 0 && self->state) {
        self->slot.visible = visible;
        if (self->slot.visible) {
            int frames[3] = { 0, 1, 2 };
            float angles[3] = { -0.5235987f, 0.0f, 0.0f };
            unsigned char shown[3] = { 1, 1, 0 };
            signed char k;

            self->work.flags[0]++;
            if (self->work.flags[0] >= 15) {
                self->work.flags[0] = 0;
            }
            k = frames[self->work.flags[0] / 5];
            Vec3_Copy(&self->pos, &pos);
            self->rot.z = angles[k];
            self->scale = scale;
            self->slot.alpha = alpha;
            VfxSlot_SetPositionFromVec(&self->slot, self->pos);
            DrawEffect_UpdateSlotRotScale(self);
            self->slot.visible = shown[k];
        } else {
            self->work.flags[0] = 0;
        }
    }
}

extern "C" void VfxLaughInner_Tick(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 0x56, 0);
        self->slot.visible = 1;
        self->work.flags[0] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}
