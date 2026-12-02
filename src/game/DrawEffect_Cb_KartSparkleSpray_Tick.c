/* DrawEffect_Cb_KartSparkleSpray_Tick (0x800C9BE8): sparkle spray puff
 * (resource 0x6D) with a random roll that drifts backward. Variant 0 is a
 * small long-lived puff; other variants are large, grow slowly and fade
 * in to half opacity. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5658; /* 1.0 */
extern const float lbl_806D565C; /* 0.0 */
extern const float lbl_806D5660; /* deg->rad */
extern const float lbl_806D5664; /* -180.0 */
extern const float lbl_806D5668; /* 180.0 */
extern const float lbl_806D566C; /* 0.6 */
extern const float lbl_806D5670; /* 0.7 */
extern const float lbl_806D5674; /* 1.5 */
extern const float lbl_806D5678; /* 2.5 */
extern const float lbl_806D567C; /* 0.15 */
extern const float lbl_806D5680; /* 0.25 */
extern const float lbl_806D5684; /* 0.05 */
extern const float lbl_806D5688; /* pi */
extern const float lbl_806D568C; /* 0.02 */
extern const float lbl_806D5690; /* 0.3 */
extern const float lbl_806D5694; /* 0.9 */
extern const float lbl_806D5698; /* 30.0 */
extern const float lbl_806D569C; /* 45.0 */
extern const float lbl_806D56A0; /* 0.01 */
extern const float lbl_806D56A4; /* 0.5 */
extern const float lbl_806D56A8; /* 0.002 */
extern const float lbl_806D56AC; /* 20.0 */

void DrawEffect_Cb_KartSparkleSpray_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->param[3] = lbl_806D5658;
        self->slot.alpha = lbl_806D565C;
        self->rot.z = lbl_806D5660 * Rand_RangeFloat(lbl_806D5664, lbl_806D5668);
        if (self->variant == 0) {
            GetSpawnPosition(&self->slot.color, lbl_806D566C, lbl_806D566C, lbl_806D5670);
            self->param[0] = Rand_RangeFloat(lbl_806D5674, lbl_806D5678);
            GetSpawnPosition(&self->vel, 0.0f, Rand_RangeFloat(lbl_806D567C, lbl_806D5680), Rand_RangeFloat(lbl_806D5684, lbl_806D567C));
            Vec2_RotateY(&self->vel, &self->vel, lbl_806D5688);
            self->timers[0] = 600;
            self->param[1] = lbl_806D568C;
            self->param[2] = lbl_806D5690;
        } else {
            GetSpawnPosition(&self->slot.color, lbl_806D5694, lbl_806D5694, lbl_806D5658);
            self->param[0] = Rand_RangeFloat(lbl_806D5698, lbl_806D569C);
            GetSpawnPosition(&self->vel, lbl_806D565C, lbl_806D5658, Rand_RangeFloat(lbl_806D5694, lbl_806D5658));
            Vec2_RotateY(&self->vel, &self->vel, lbl_806D5688);
            self->timers[0] = 500;
            self->param[1] = lbl_806D56A0;
            self->param[2] = lbl_806D56A4;
            self->slot.active = 1;
        }
        self->state++;
    case 1:
        if (self->variant != 0) {
            self->param[3] += lbl_806D56A8;
        }
        if (self->timers[0] != 0) {
            self->slot.alpha += self->param[2] / lbl_806D56AC;
            if (self->param[2] < self->slot.alpha) {
                self->slot.alpha = self->param[2];
            }
        } else {
            self->slot.alpha -= self->param[1];
            if (self->slot.alpha <= lbl_806D565C) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    self->scale = self->param[0] * self->param[3];
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(&self->slot, self->rot.z);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
