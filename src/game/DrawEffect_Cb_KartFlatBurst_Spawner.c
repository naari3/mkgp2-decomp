#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D56AC; /* 20.0 */
extern const float lbl_806D56C8; /* 8.0 */
extern const float lbl_806D56CC; /* 2.0 */
extern const float lbl_806D56D4; /* -20.0 */
extern const float lbl_806D56D8; /* 5.0 */
extern const float lbl_806D56DC; /* -2.0 */

extern void DrawEffect_Cb_KartFlatBurst_Tick(unsigned char *self);

void DrawEffect_Cb_KartFlatBurst_Spawner(DrawEffect *self)
{
    DrawEffect *e;

    switch (self->state) {
    case 0:
        self->timers[0] = 0;
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartFlatBurst_Tick);
            if (e != 0) {
                e->pos.x = Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC);
                e->pos.y = Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8);
                e->pos.z = Rand_RangeFloat(lbl_806D56DC, lbl_806D56CC);
                Vec3_Scale(lbl_806D56C8, &e->pos, &e->pos);
                Vec2_RotateY(&e->pos, &e->pos, self->rot.y);
                Vec3_Add_DestFirst(&e->pos, &self->pos, &e->pos);
            }
            self->timers[0] = 5;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
