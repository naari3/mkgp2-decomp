#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

extern const float lbl_806D51C0; /* 0.0 */


void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *self)
{
    float root[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x63);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->driver->itemBus->mask & 0x40000000ULL) {
        self->slot.alpha += 0.1f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.1f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }
    if (self->slot.alpha != lbl_806D51C0) {
        self->slot.visible = 1;
    } else {
        self->slot.visible = 0;
    }
    if (self->slot.visible) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
