#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern void DrawEffect_Cb_KartVfx_Bind6_YawZ(unsigned char *self);
extern void DrawEffect_Cb_KartVfx_Bind4or5_Variant(unsigned char *self);

void DrawEffect_Cb_BurstSpawner_Bind6Then4or5(DrawEffect *self)
{
    unsigned char *child;
    int i;

    switch (self->state) {
    case 0:
        child = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind6_YawZ);
        if (child != 0) {
            *(void **)(child + 0x11C) = self->driver;
        }
        self->timers[0] = 0xE;
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            for (i = 0; i < 2; i++) {
                child = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind4or5_Variant);
                if (child != 0) {
                    *(int *)(child + 0x10) = (unsigned char)i;
                    *(void **)(child + 0x11C) = self->driver;
                }
            }
            DrawEffect_Free(self);
            return;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}
