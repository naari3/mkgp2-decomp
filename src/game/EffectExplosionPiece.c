/* One piece of an explosion: a puff that grows, fades and follows its kart. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D54B0, lbl_806D54B4, lbl_806D54B8, lbl_806D54C0;
extern const float lbl_806D54C4, lbl_806D54C8, lbl_806D54CC, lbl_806D54E0;
extern const float lbl_806D54E8, lbl_806D54F4, lbl_806D54F8, lbl_806D54FC;
extern const float lbl_806D5500, lbl_806D5504, lbl_806D5508, lbl_806D550C;
extern const float lbl_806D5510, lbl_806D5514, lbl_806D5518, lbl_806D551C;
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_ExplosionPiece_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case 0:
        switch (effect->flags[2]) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x6D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x6F, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x6E, 0); break;
        }
        Vec3_Copy(&effect->slot.color, &effect->offset);
        if (effect->flags[0] == 0) effect->param[0] = 1.0f;
        else effect->param[0] = lbl_806D54E8;
        switch (effect->flags[1]) {
        case 1: effect->param[1] = lbl_806D54C0 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 2: effect->param[1] = Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 3: effect->param[1] = lbl_806D54E0 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 4: effect->param[1] = lbl_806D5500 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        }
        if (effect->flags[0] == 0) effect->param[2] = lbl_806D54E8;
        else effect->param[2] = 1.0f;
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        effect->param[3] = lbl_806D54C4 * Rand_RangeFloat(lbl_806D5504, lbl_806D5508);
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        GetSpawnPosition(&effect->origin, lbl_806D54E8, lbl_806D54E8, lbl_806D54E8);
        effect->timers[0] = 15;
        effect->param[4] = 1.0f;
        ++effect->state;
        break;
    case 1:
        {
            float limit;
            effect->param[0] += lbl_806D54B4;
            limit = 1.0f;
            if (limit <= effect->param[0]) effect->param[0] = limit;
        }
        {
            float limit;
            effect->param[2] += lbl_806D54B4;
            limit = 1.0f;
            if (limit <= effect->param[2]) effect->param[2] = limit;
        }
        if (1.0f <= effect->param[0] && 1.0f <= effect->param[2]) ++effect->state;
        break;
    case 2:
        effect->param[0] += lbl_806D550C;
        effect->param[2] -= lbl_806D5510;
        if (effect->param[2] < lbl_806D54E8) { DrawEffect_Free(effect); return; }
        break;
    }
    if (effect->timers[0] == 0) {
        float zero;
        effect->param[4] -= lbl_806D5514;
        zero = 0.0f;
        if (effect->param[4] < zero) effect->param[4] = zero;
    }
    Vec3_Scale(lbl_806D5518, &effect->vel, &effect->vel);
    effect->vel.y += lbl_806D54F4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Scale(effect->param[4], &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
        Vec3_Copy(&effect->origin, &delta);
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[3]);
    switch (effect->flags[2]) {
    case 0: effect->scale = lbl_806D54B0 * (effect->param[0] * effect->param[1]); break;
    case 1: effect->scale = lbl_806D5508 * (effect->param[0] * effect->param[1]); break;
    case 2: effect->scale = lbl_806D5508 * (effect->param[0] * effect->param[1]); break;
    }
    switch (effect->flags[3]) {
    case 0: effect->slot.alpha = lbl_806D54C0 * effect->param[2]; break;
    case 1: effect->slot.alpha = effect->param[2]; break;
    case 2: effect->slot.alpha = lbl_806D551C * effect->param[2]; break;
    }
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}
