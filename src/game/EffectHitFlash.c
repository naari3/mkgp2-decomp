/* Hit flash: a spark that drifts with its kart or tracks an item. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

/* The item a flash tracks. */
typedef struct HitItem { unsigned char pad[0xA0]; Vec position; } HitItem;
#define HIT_ITEM(e) ((HitItem *)(e)->target)

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54B0, lbl_806D54B4;
extern const float lbl_806D54B8, lbl_806D54BC, lbl_806D54C0, lbl_806D54C4;
extern const float lbl_806D54C8, lbl_806D54CC, lbl_806D54D0, lbl_806D54D4;
extern const float lbl_806D54D8, lbl_806D54DC, lbl_806D54E0, lbl_806D54E4;
extern const float lbl_806D54E8, lbl_806D54EC, lbl_806D54F0, lbl_806D54F4;
double FAbs_FloatAsDouble(float);
int Item_AdvanceTrackedHomingState(HitItem *, Vec *, float);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_HitFlash_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case 0:
        switch (effect->variant) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x4D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x80, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x81, 0); break;
        case 3: VfxSlot_BindResourceEx(&effect->slot, 0x57, 0); break;
        case 4: VfxSlot_BindResourceEx(&effect->slot, 0x58, 0); break;
        }
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        switch (effect->variant) {
        case 0: break;
        case 1: effect->param[0] *= lbl_806D54B0; break;
        case 2: break;
        case 3: effect->param[0] *= lbl_806D54B4; break;
        case 4: effect->param[0] *= lbl_806D54B4; break;
        }
        if (effect->flags[0]) effect->param[0] *= lbl_806D54B0;
        effect->param[1] = lbl_806D54B8;
        effect->param[2] = Rand_RangeFloat(lbl_806D54BC, lbl_806D54C0);
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        effect->param[3] = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54D0, lbl_806D54D4);
        effect->timers[0] = 30;
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        if (HIT_ITEM(effect)) {
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &HIT_ITEM(effect)->position);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            effect->param[4] = Rand_RangeFloat(lbl_806D54C0, lbl_806D54E0);
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->timers[0] == 0) {
        effect->param[1] -= lbl_806D54E4;
        if (effect->param[1] < lbl_806D54E8) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->vel.y += lbl_806D54EC;
    effect->vel.x *= lbl_806D54F0;
    effect->vel.z *= lbl_806D54F0;
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[3]);
    if (FAbs_FloatAsDouble(effect->param[2]) < lbl_806D54F4) effect->param[2] = lbl_806D54E8;
    else if (effect->param[2] < lbl_806D54E8) effect->param[2] += lbl_806D54F4;
    else effect->param[2] -= lbl_806D54F4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
    }
    if (HIT_ITEM(effect)) {
        if (Item_AdvanceTrackedHomingState(HIT_ITEM(effect), &effect->offset, effect->param[4]) == 1) effect->timers[0] = 0;
        Vec3_Add_DestFirst(&effect->pos, &HIT_ITEM(effect)->position, &effect->offset);
    }
    effect->scale = effect->param[0] * effect->param[1];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    {
        float one, anisotropy, scale;
        anisotropy = effect->param[2];
        one = lbl_806D54B8;
        scale = effect->scale;
        VfxSlot_SetScaleVec3(&effect->slot, scale * (one + anisotropy), scale * (one - anisotropy), scale);
    }
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}
