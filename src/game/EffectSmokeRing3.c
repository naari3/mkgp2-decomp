/* Three-child smoke ring. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/SmokeVec.h"

extern const SmokeVec Effect_SmokeRing3_Update_rodata_8032A730, Effect_SmokeRing3_Update_rodata_8032A73C;
extern const float lbl_806D5478, lbl_806D5400, lbl_806D5498;
extern const float lbl_806D5450, lbl_806D5480;
extern void DrawEffect_NoopUpdate(DrawEffect *self);
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_SmokeRing3_Update(DrawEffect *effect) {
    SmokeVec angles;
    SmokeVec tilts;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 3; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                VfxSlot_BindResourceEx(&group->children[i]->slot, 0x11, 0);
                group->children[i]->scale = lbl_806D5478;
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
            }
        }
        group->param[0] = 0.0f;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        for (i = 0; i < 3; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
        DrawEffect_Free(effect);
        return;
    }
    group->param[0] = BuildOrientationFromYaw(lbl_806D5498 + group->param[0]);
    for (i = 0; i < 3; ++i) {
        DrawEffect *child = group->children[i];
        if (child) {
            angles = Effect_SmokeRing3_Update_rodata_8032A730;
            tilts = Effect_SmokeRing3_Update_rodata_8032A73C;
            GetSpawnPosition(&child->pos, 0.0f, 0.0f, lbl_806D5450);
            Vec2_RotateY(&group->children[i]->pos, &group->children[i]->pos, group->param[0] + angles.v[i]);
            Vec2_RotateX(&group->children[i]->pos, &group->children[i]->pos, tilts.v[i]);
            Vec3_Add_DestFirst(&group->children[i]->pos, &effect->pos, &group->children[i]->pos);
            group->children[i]->pos.y += lbl_806D5480;
            VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
        }
    }
}
