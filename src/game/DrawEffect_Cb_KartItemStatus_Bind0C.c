/* DrawEffect_Cb_KartItemStatus_Bind0C (0x800B6FA0): per-character item
 * status overlay (resource 0xC) on the kart's root matrix. It scrolls its
 * UVs in bursts with random pauses and fades in while the driver's 0x400000
 * status flag is set. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

extern Vec DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[11];
extern int Rand_RangeInt(int lo, int hi);
extern void VfxSlot_SetUVScroll(void *slot, float u, float v);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);
extern double sin(double x);

void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0xC);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 0.0f;
        switch ((unsigned int)self->driver->chara) {
        case 0: self->variant = 0; break;
        case 1: self->variant = 1; break;
        case 5: self->variant = 2; break;
        case 4: self->variant = 3; break;
        case 2: self->variant = 4; break;
        case 3: self->variant = 5; break;
        case 7: self->variant = 6; break;
        case 6: self->variant = 7; break;
        case 8: self->variant = 8; break;
        case 9: self->variant = 9; break;
        case 10: self->variant = 10; break;
        }
        self->param[0] = 0.0f;
        self->timers[0] = 0;
        self->flags[0] = -1;
        self->flags[1] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[0] == 0) {
        if (1.0f <= self->param[0]) {
            VfxSlot_SetUVScroll(&self->slot, 0.0f, 0.0f);
            self->param[0] = 0.0f;
            self->timers[0] = Rand_RangeInt(1, 5) * 60;
        } else {
            self->param[0] += 0.06666667f;
            VfxSlot_SetUVScroll(&self->slot, -0.06666667f, -0.06666667f);
        }
        {
            float s = sin(0.017453289f * (180.0f * self->param[0]));
            float k = 0.6f * s + 1.0f;
            GetSpawnPosition(&self->slot.color, k, k, k);
        }
    }
    if (self->driver->itemBus->mask & 0x400000ULL) {
        self->slot.alpha += 0.05f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Matrix4_Identity(scale);
    Mtx44_Scale_PerAxis(scale, scale, DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].x, DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].y,
                        DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].z);
    Matrix4_Multiply(root, scale, root);
    DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    self->scale = 1.0f;
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
