/* The kart aura: a parent effect and its six independently owned children. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

extern const float lbl_806D5494, lbl_806D5400, lbl_806D546C, lbl_806D5420, lbl_806D5454;

void Effect_KartAuraChild_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x49, 0);
        effect->slot.visible = 0;
        ++effect->state;
    case 1:
        if (effect->finished) {
            Vec3_Subtract_DestFirst(&effect->vel, &effect->origin, &effect->offset);
            if (effect->driver)
                Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
            ++effect->state;
        }
        break;
    case 2:
        effect->slot.alpha -= lbl_806D5494;
        if (effect->slot.alpha < lbl_806D5400) {
            DrawEffect_Free(effect);
            break;
        }
        Vec3_Scale(lbl_806D546C, &effect->vel, &effect->vel);
        effect->vel.y = lbl_806D5420;
        effect->scale += lbl_806D5454;
        if (effect->driver) {
            Vec translation;
            Vec delta;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
            Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
            Vec3_Copy(&effect->offset, &translation);
        }
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
        {
            Vec position = effect->pos;
            VfxSlot_SetPositionFromVec(&effect->slot, &position);
        }
        VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
        break;
    }
}

void Effect_KartAuraCompound_Update(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 6; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_KartAuraChild_Update);
            if (group->children[i])
                Vec3_Copy(&group->children[i]->pos, &effect->pos);
        }
        group->flags[0] = 0;
        group->param[0] = lbl_806D5400;
        ++effect->state;
    case 1:
        switch (effect->finished) {
        case 1:
            for (i = 0; i < 6; ++i) {
                if (group->children[i]) {
                    group->children[i]->driver = group->driver;
                    group->children[i]->finished = 1;
                    group->children[i] = 0;
                }
            }
            DrawEffect_Free(effect);
            break;
        case 2:
            for (i = 0; i < 6; ++i) {
                DrawEffect_Free(group->children[i]);
                group->children[i] = 0;
            }
            DrawEffect_Free(effect);
            break;
        }
        break;
    }
}
