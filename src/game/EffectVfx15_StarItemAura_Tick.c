/* EffectVfx15_StarItemAura_Tick (0x800BE3A0): star-item aura (resource 0xF)
 * on the kart root, turned 180 degrees about Y. It fades in while the
 * linked item is in state 6 and plays faster with the item's speed. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D51D0; /* 3.0 */
extern const float lbl_806D5348; /* pi */
extern void VfxSlot_SetAnimSpeed(void *slot, float speed);
extern void Matrix4_PreMultiplyRotY(float dst[4][4], float src[4][4], float angle);

void EffectVfx15_StarItemAura_Tick(DrawEffect *self)
{
    float root[4][4];
    float rot[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0xF);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = lbl_806D51C4;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->child != 0) {
        float speed;
        if ((int)self->child[0xD4] == 6 || (int)self->child[0xD5] == 6) {
            self->slot.alpha += lbl_806D51C8;
            if (1.0f < self->slot.alpha) {
                self->slot.alpha = 1.0f;
            }
            self->slot.visible = 1;
        } else {
            self->slot.alpha -= lbl_806D51C8;
            if (self->slot.alpha < 0.0f) {
                self->slot.alpha = 0.0f;
                self->slot.visible = 0;
            }
        }
        speed = Vec3_Magnitude_Wrapper((Vec *)(self->child + 0xE4)) / 3.0f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        if (3.0f < speed) {
            speed = 3.0f;
        }
        VfxSlot_SetAnimSpeed(&self->slot, speed);
    }

    if (self->slot.alpha < 0.0f) {
        self->slot.visible = 0;
    } else if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    if (self->slot.visible && self->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Matrix4_Identity(rot);
        Matrix4_PreMultiplyRotY(rot, rot, lbl_806D5348);
        Matrix4_Multiply(root, rot, root);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}
