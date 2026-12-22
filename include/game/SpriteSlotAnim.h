#ifndef GAME_SPRITESLOTANIM_H
#define GAME_SPRITESLOTANIM_H

#include "game/ItemModelTables.h"
#include "game/types/SpriteSlot.h"

struct clNormal3D;
#ifdef __cplusplus
extern "C" {
#endif
int clNormal3D_SetScale(struct clNormal3D *, float, struct clNormal3D *, float, float, float);
int Object_SetField14_IfValid(struct clNormal3D *, float);
#ifdef __cplusplus
}
#endif

static inline SpriteAnimEntry *SpriteSlot_GetAnim(SpriteSlot *slot)
{
    return &g_itemDescriptorTable[slot->cls].anims[slot->anim];
}

static inline float SpriteSlot_GetFrame(SpriteSlot *slot)
{
    SpriteAnimEntry *e = SpriteSlot_GetAnim(slot);
    return e->start + slot->frame;
}

static void SpriteSlot_ClearField14(SpriteSlot *slot)
{
    Object_SetField14_IfValid((struct clNormal3D *)slot->object, 0.0f);
}

static inline void SpriteSlot_SetAnimFrame(SpriteSlot *slot, signed char anim, float frame)
{
    float t;

    if (slot->object == 0) {
        return;
    }
    slot->anim = anim;
    t = frame + g_itemDescriptorTable[slot->cls].anims[slot->anim].start;
    if (g_itemDescriptorTable[slot->cls].anims[slot->anim].end < t) {
        t = g_itemDescriptorTable[slot->cls].anims[slot->anim].end;
    }
    slot->state = 0;
    slot->frame = t - g_itemDescriptorTable[slot->cls].anims[slot->anim].start;
    clNormal3D_SetScale((struct clNormal3D *)slot->object, SpriteSlot_GetFrame(slot), 0, 1.0f, 0.0f,
                        0.0f);
    SpriteSlot_ClearField14(slot);
}

#endif /* GAME_SPRITESLOTANIM_H */
