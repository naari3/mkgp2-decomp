/* 0x800B0454..0x800B0654: the laugh lines of the laughing bag
 * (ef_warai_line.dat, Item_WaraiBukuro). */
#include "game/DegToRad.h"
#include "game/DrawEffectAccess.h"
#include "game/DrawEffectSlotInline.h"
#include "game/types/DrawEffect.h"
#include "game/types/VfxSlot.h"
#include "game/VfxLaugh.h"

/* The effect's callback: binds ef_warai_line.dat;
 * DrawEffect::WaraiLine_FollowItem moves it. */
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
void DrawEffect::WaraiLine_FollowItem(Vec pos, unsigned char visible, float scale, float alpha)
{
    if (this != 0 && state) {
        slot.visible = visible;
        if (slot.visible) {
            int frames[3] = { 0, 1, 2 };
            float angles[3] = { DEG_TO_RAD(-30.0f), 0.0f, 0.0f };
            unsigned char shown[3] = { 1, 1, 0 };

            work.flags[0]++;
            if (work.flags[0] >= 15) {
                work.flags[0] = 0;
            }
            signed char k = frames[work.flags[0] / 5];
            Vec3_Copy(&this->pos, &pos);
            rot.z = angles[k];
            this->scale = scale;
            slot.alpha = alpha;
            slot.SetPositionFromVec(this->pos);
            DrawEffect_UpdateSlotRotScale(this);
            slot.visible = shown[k];
        } else {
            work.flags[0] = 0;
        }
    }
}
