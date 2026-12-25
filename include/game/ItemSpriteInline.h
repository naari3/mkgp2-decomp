#ifndef GAME_ITEMSPRITEINLINE_H
#define GAME_ITEMSPRITEINLINE_H

/* Writes to an item object's sprite that the item ticks repeat. In their
 * own header so that only their users carry the inlines. */

#include "game/types/ItemObject.h"

/* Start fading the sprite in: transparent now, alpha animated from here. */
static inline void Item_BeginFadeIn(ItemObject *item)
{
    item->sprite.animated = 1;
    item->sprite.alpha = 0.0f;
}

#endif /* GAME_ITEMSPRITEINLINE_H */
