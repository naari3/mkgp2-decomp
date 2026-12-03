/* Places the eight children of a spark spray around its position. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group;
        DrawEffect *child;
        Vec3_Copy(&effect->pos, position);
        effect->scale = scale;
        group = (DrawEffectLinks *)&effect->target;
        effect->slot.alpha = alpha;
        { int i; for (i = 0; i < 8; ++i) {
            child = group->children[i];
            if (child) {
                Vec offset;
                Vec3_Scale(scale, &offset, &child->offset);
                Vec3_Add_DestFirst(&child->pos, position, &offset);
                child->pos.y += child->param[2];
                VfxSlot_SetPositionFromVec_ByValue(&child->slot, child->pos);
                VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                VfxSlot_SetScaleUniform(child->scale, &child->slot);
                child->slot.alpha = alpha;
                if (!group->children[i]->finished) child->slot.visible = 1;
            }
        } }
    }
}
