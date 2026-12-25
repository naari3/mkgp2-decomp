#ifndef GAME_ITEMSPRITEANIM_H
#define GAME_ITEMSPRITEANIM_H

/* Switching an item's sprite animation, as the item ticks write it. In
 * its own header so that only its users carry the inline. */

#include "game/types/ItemObject.h"

struct SpriteSlot;
#ifdef __cplusplus
extern "C" {
#endif
void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int anim, float frame);
void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);
#ifdef __cplusplus
}
#endif

/* Start sprite animation `anim` from its first frame, at scale 1. */
static inline void Item_StartSpriteAnim(ItemObject *item, int anim)
{
    SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, anim, 0.0f);
    SpriteSlot_SetScale(&item->sprite, 1.0f);
}

#endif /* GAME_ITEMSPRITEANIM_H */
