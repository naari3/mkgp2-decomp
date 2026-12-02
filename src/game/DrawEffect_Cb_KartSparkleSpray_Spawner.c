#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern void DrawEffect_Cb_KartSparkleSpray_Tick(unsigned char *self);
extern int Rand_RangeInt(int lo, int hi);

void DrawEffect_Cb_KartSparkleSpray_Spawner(DrawEffect *self)
{
    unsigned char *e;

    switch (self->state) {
    case 0:
        switch (self->type) {
        case 0xA:
            self->variant = 0;
            break;
        case 0xB:
            self->variant = 1;
            break;
        }
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->timers[0] == 0) {
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartSparkleSpray_Tick);
        if (e != 0) {
            Vec3_Copy((Vec *)(e + 0x8C), &self->pos);
            *(int *)(e + 0x10) = self->variant;
        }
        if (self->variant == 0) {
            self->timers[0] = (unsigned char)Rand_RangeInt(0x1E, 0x32);
        } else {
            self->timers[0] = (unsigned char)Rand_RangeInt(0x5A, 0x96);
        }
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
