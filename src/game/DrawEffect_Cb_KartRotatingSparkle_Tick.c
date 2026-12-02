/* DrawEffect_Cb_KartRotatingSparkle_Tick (0x800CA000): tumbling sparkle
 * (resource 0x87 or 0x88) with random spin rates. It bobs by |f(yaw)|,
 * lives 120 frames and then fades out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D5660; /* deg->rad */
extern const float lbl_806D5664; /* -180.0 */
extern const float lbl_806D5668; /* 180.0 */
extern const float lbl_806D5684; /* 0.05 */
extern const float lbl_806D56B0; /* 0.2 */
extern const float lbl_806D56B4; /* -10.0 */
extern const float lbl_806D56B8; /* 10.0 */
extern const float lbl_806D56BC; /* -0.05 */
extern const float lbl_806D56C0; /* -0.2 */
extern double cos(double x);
extern float FAbs_FloatAsDouble(float x);

void DrawEffect_Cb_KartRotatingSparkle_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        if (self->variant == 0) {
            VfxSlot_BindResource(&self->slot, 0x87);
        } else {
            VfxSlot_BindResource(&self->slot, 0x88);
        }
        self->scale = lbl_806D56B0;
        self->timers[0] = 0x78;
        self->rot.x = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->rot.y = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        self->param[0] = lbl_806D5660 * Rand_RangeFloat(lbl_806D56B4, lbl_806D56B8);
        self->param[1] = lbl_806D5660 * Rand_RangeFloat(lbl_806D56B4, lbl_806D56B8);
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D5684;
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->rot.x = BuildOrientationFromYaw(self->rot.x + self->param[0]);
    self->rot.y = BuildOrientationFromYaw(self->rot.y + self->param[1]);
    self->vel.y = lbl_806D56C0 * FAbs_FloatAsDouble((float)cos(self->rot.x)) + lbl_806D56BC;
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer((unsigned int *)(&self->timers[0]));
}
