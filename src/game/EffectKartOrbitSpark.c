/* Kart-relative orbit spark. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54E8;
extern const float lbl_806D5520, lbl_806D54E0, lbl_806D54BC;
extern const float lbl_806D5524, lbl_806D5528, lbl_806D54B8;
extern const float lbl_806D54C0, lbl_806D5510;
double sin(double);
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_KartOrbitSpark_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        effect->pos.x += Rand_RangeFloat(lbl_806D5520, lbl_806D54E0);
        effect->pos.y += Rand_RangeFloat(lbl_806D54BC, lbl_806D54E0);
        effect->pos.z += Rand_RangeFloat(lbl_806D5520, lbl_806D54E0);
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &translation);
        } else {
            Vec3_Copy(&effect->offset, &effect->pos);
        }
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        ++effect->state;
    case 1:
    {
        float wave, pulse;
        effect->offset.y -= lbl_806D5524;
        effect->param[1] = BuildOrientationFromYaw(lbl_806D5528 + effect->param[1]);
        wave = (float)sin(effect->param[1]);
        pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
        effect->scale = effect->param[0] * pulse;
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Add_DestFirst(&effect->pos, &translation, &effect->offset);
        } else {
            Vec3_Copy(&effect->pos, &effect->offset);
        }
        effect->param[0] -= lbl_806D5510;
        if (effect->param[0] < lbl_806D54E8) {
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    }
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}
