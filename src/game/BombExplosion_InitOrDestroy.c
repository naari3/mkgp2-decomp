#include "game/types/ItemObject.h"
#include "game/DrawEffectAccess.h"

extern const float lbl_806D63AC; /* 0.3 */

#include "game/types/BombWork.h"

extern void DrawEffect_NoopUpdate(unsigned char *self);
extern void VfxSlot_SetAnimSpeed(void *slot, float speed);
extern void SpriteSlot_Container_Free(ItemObject *self);

void BombExplosion_InitOrDestroy(ItemObject *self)
{
    BombWork *work = (BombWork *)self->work;
    int i;

    switch (self->state) {
    case 0:
        self->released = 0;
        self->kind = 0x53;
        self->sprite.cls = 0x9B;
        work->fx[0] = (unsigned char *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
        if (work->fx[0] != 0) {
            VfxSlot_BindResource(SLOT(work->fx[0]), 0x4F);
            VfxSlot_SetMatrixSourceEnabled(SLOT(work->fx[0]), 1);
            work->fx[0][0x14] = 4;
            VfxSlot_SetAnimSpeed(SLOT(work->fx[0]), lbl_806D63AC);
            work->fx[0][0x28] = 0;
        }
        for (i = 1; i < 4; i++) {
            work->fx[i] = (unsigned char *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->fx[i] != 0) {
                VfxSlot_BindResource(SLOT(work->fx[i]), 0x8A);
                VfxSlot_SetMatrixSourceEnabled(SLOT(work->fx[i]), 1);
                work->fx[i][0x14] = 4;
                work->fx[i][0x28] = 0;
            }
        }
        self->state = 1;
    case 1:
        if (work->launch) {
            DrawEffect_Free(work->fx[0]);
            work->fx[0] = 0;
            for (i = 1; i < 4; i++) {
                DrawEffect_Free(work->fx[i]);
                work->fx[i] = 0;
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}
