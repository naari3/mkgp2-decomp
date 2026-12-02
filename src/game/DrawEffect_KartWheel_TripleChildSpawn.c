#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

typedef struct WheelWork {
    unsigned char pad00[0x10];
    DrawEffect *children[3];  /* 0x0DC */
} WheelWork;

extern void DrawEffect_NoopUpdate(unsigned char *self);

void DrawEffect_KartWheel_TripleChildSpawn(DrawEffect *self)
{
    WheelWork *work = (WheelWork *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->children[i] != 0) {
                if (i == 0) {
                    VfxSlot_BindResourceEx(&work->children[i]->slot, 0x55, 0);
                } else {
                    VfxSlot_BindResourceEx(&work->children[i]->slot, 0x54, 0);
                }
                work->children[i]->slot.visible = 0;
                if (i == 2) {
                    work->children[i]->param[0] = 0.5f;
                }
            }
        }
        self->state++;
    case 1:
        if (self->finished) {
            for (i = 0; i < 3; i++) {
                DrawEffect_Free(work->children[i]);
                work->children[i] = 0;
            }
            DrawEffect_Free(self);
        }
        break;
    }
}
