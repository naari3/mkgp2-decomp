#ifndef GAME_ITEMSPRITEINLINE_H
#define GAME_ITEMSPRITEINLINE_H

/* Writes to an item object's sprite that the item ticks repeat. In their
 * own header so that only their users carry the inlines. */

#include "game/types/ItemObject.h"

struct KartDriver;
#ifdef __cplusplus
extern "C" {
#endif
unsigned char FinalLapCoinJump_CheckActiveForObject(struct KartDriver *kart);
#ifdef __cplusplus
}
#endif

/* Start fading the sprite in: transparent now, alpha animated from here. */
static inline void Item_BeginFadeIn(ItemObject *item)
{
    item->sprite.animated = 1;
    item->sprite.alpha = 0.0f;
}

/* Hide the sprite while `kart` is in its final-lap coin jump, show it
 * otherwise. */
static inline void Item_HideDuringCoinJump(ItemObject *item, struct KartDriver *kart)
{
    if (FinalLapCoinJump_CheckActiveForObject(kart) != 0) {
        item->sprite.animated = 0;
    } else {
        item->sprite.animated = 1;
    }
}

#endif /* GAME_ITEMSPRITEINLINE_H */
