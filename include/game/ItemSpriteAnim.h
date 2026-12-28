#ifndef GAME_ITEMSPRITEANIM_H
#define GAME_ITEMSPRITEANIM_H

/* Switching an item's sprite animation, as the item ticks write it. In
 * its own header so that only its users carry the inline. */

#include "game/types/ItemObject.h"

struct SpriteSlot;
extern "C" {
}

/* Start sprite animation `anim` from its first frame, at scale 1. */
static inline void Item_StartSpriteAnim(ItemObject *item, int anim)
{
    item->sprite.SetAnimFrameAndApplyScale(anim, 0.0f);
    item->sprite.SetScale(1.0f);
}

#endif /* GAME_ITEMSPRITEANIM_H */
