#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D555C; /* 0.0 */
extern const float lbl_806D5588; /* pi/2 */
extern const float lbl_806D55A0; /* 0.05 */
extern const float lbl_806D55AC; /* 2.0 */
extern const float lbl_806D5630; /* 1.5 */

void DrawEffect_Cb_CircleFlare_Tick(DrawEffect *self)
{
    Vec rot;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x8E);
        GetSpawnPosition(&self->vel, lbl_806D555C, lbl_806D555C, lbl_806D5630);
        Vec2_RotateY(&self->vel, &self->vel, self->rot.y);
        self->rot.y = BuildOrientationFromYaw(self->rot.y - lbl_806D5588);
        rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
        self->scale = lbl_806D55AC;
        VfxSlot_SetScaleUniform(&self->slot, self->scale);
        self->timers[0] = 5;
        self->state++;
        break;
    case 1:
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D55A0;
        if (self->slot.alpha < lbl_806D555C) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
