/* Wave glow follows the kart root with a local-space offset. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const Vec Effect_KartWaveGlow_Update_rodata_8032A748;
extern const float lbl_806D540C, lbl_806D5424;
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void VfxSlot_SetAnimSpeed(void *slot, float speed);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_KartWaveGlow_Update(DrawEffect *effect) {
    float matrix[4][4];
    switch (effect->state) {
    case 0:
        if (effect->driver == 0) {
            DrawEffect_Free(effect);
            return;
        }
        VfxSlot_BindResourceEx(&effect->slot, 0x64, 0);
        VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D540C);
        effect->scale = lbl_806D5424;
        VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
        ++effect->state;
        break;
    case 1:
        break;
    }
    if ((signed char)effect->slot.animDone == 1) {
        DrawEffect_Free(effect);
        return;
    }
    Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(effect->driver));
    Mtx44_TransformVec3_ByValue(&effect->pos, matrix, Effect_KartWaveGlow_Update_rodata_8032A748);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}
