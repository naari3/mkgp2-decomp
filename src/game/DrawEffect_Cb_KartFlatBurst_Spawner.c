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
    unsigned char *e;

    switch (self->state) {
    case 0:
        self->timers[0] = 0;
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartFlatBurst_Tick);
            if (e != 0) {
                ((Vec *)(e + 0x8C))->x = Rand_RangeFloat(lbl_806D56D4, lbl_806D56AC);
                ((Vec *)(e + 0x8C))->y = Rand_RangeFloat(lbl_806D56CC, lbl_806D56D8);
                ((Vec *)(e + 0x8C))->z = Rand_RangeFloat(lbl_806D56DC, lbl_806D56CC);
                Vec3_Scale((Vec *)(e + 0x8C), (Vec *)(e + 0x8C), lbl_806D56C8);
                Vec2_RotateY((Vec *)(e + 0x8C), (Vec *)(e + 0x8C), self->rot.y);
                Vec3_Add_DestFirst((Vec *)(e + 0x8C), &self->pos, (Vec *)(e + 0x8C));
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
