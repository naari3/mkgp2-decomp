/* EffectVfx7F_PulseFan_Tick (0x800C34F8): pulsing fan sprite (resource
 * 0x7F). It waits a random 0..119 frames hidden, then plays one 36-frame
 * pulse (scale 1 + sin over a full turn) while spinning in a random
 * direction, and goes back to waiting. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D53E8; /* 0.8 */
extern const float lbl_806D53EC; /* deg->rad */
extern const float lbl_806D53F0; /* -180.0 */
extern const float lbl_806D53F4; /* 180.0 */
extern const float lbl_806D5400; /* 0.0 */
extern const float lbl_806D5408; /* 1.2 */
extern const float lbl_806D540C; /* 0.5 */
extern const float lbl_806D5424; /* 1.0 */
extern const float lbl_806D5434; /* -1.0 */
extern const float lbl_806D543C; /* 270.0 */
extern const float lbl_806D544C; /* 2.0 */
extern const float lbl_806D5458; /* 90.0 */
extern const float lbl_806D5468; /* 1/36 */
extern int Rand_RangeIntMax(int max);
extern double sin(double x);

void EffectVfx7F_PulseFan_Tick(DrawEffect *self)
{
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x7F, 0);
        self->state++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            self->slot.visible = 0;
            self->timers[0] = Rand_RangeIntMax(120);
            self->step++;
        case 1:
            break;
        }
        if (self->timers[0] == 0) {
            self->state++;
            self->step = 0;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->slot.visible = 1;
            self->param[0] = lbl_806D5400;
            self->rot.z = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
            if (Rand_RangeIntMax(15) % 2) {
                self->param[1] = lbl_806D5424;
            } else {
                self->param[1] = lbl_806D5434;
            }
            self->param[2] = lbl_806D544C * Rand_RangeFloat(lbl_806D53E8, lbl_806D5408);
            self->step++;
        case 1:
            break;
        }
        {
            Vec pos = self->pos;
            VfxSlot_SetPositionFromVec(&self->slot, &pos);
        }
        self->rot.z = BuildOrientationFromYaw(lbl_806D53EC * (lbl_806D544C * self->param[1]) + self->rot.z);
        VfxSlot_SetRotationZ(&self->slot, self->rot.z);
        if (self->param[0] < lbl_806D540C) {
            s = lbl_806D5424 + (float)sin(lbl_806D53EC * (lbl_806D5458 * (lbl_806D544C * self->param[0]) + lbl_806D543C));
        } else {
            s = lbl_806D5424 + (float)sin(lbl_806D53EC * (lbl_806D5458 * (lbl_806D544C * (self->param[0] - lbl_806D540C)) + lbl_806D53F4));
        }
        VfxSlot_SetScaleUniform(&self->slot, s * (self->scale * self->param[2]));
        self->param[0] += lbl_806D5468;
        if (lbl_806D5424 < self->param[0]) {
            self->state = 1;
            self->step = 0;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
