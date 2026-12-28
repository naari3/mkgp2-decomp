/* 0x800B0454..0x800B0654: the laugh lines of the laughing bag
 * (ef_warai_line.dat, Item_WaraiBukuro). */
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/DrawEffect.h"
#include "game/types/VfxSlot.h"
#include "game/VfxLaugh.h"

/* The effect's callback: binds ef_warai_line.dat; Effect_WaraiLine_FollowItem moves it. */
extern "C" void Effect_WaraiLine_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_WARAI_LINE, 0);
        self->slot.visible = 1;
        self->work.flags[0] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
}

/* Places the laugh lines (ef_warai_line.dat) at pos each frame and steps
 * their three-pose wobble; Item_WaraiBukuro calls it for its effect. */
extern "C" void Effect_WaraiLine_FollowItem(DrawEffect *self, Vec pos, unsigned char visible, float scale, float alpha)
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
            self->slot.SetPositionFromVec(self->pos);
            DrawEffect_UpdateSlotRotScale(self);
            self->slot.visible = shown[k];
        } else {
            self->work.flags[0] = 0;
        }
    }
}
