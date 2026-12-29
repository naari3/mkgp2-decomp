#ifndef GAME_ITEMSPRITEINLINE_H
#define GAME_ITEMSPRITEINLINE_H

/* Writes to an item object's sprite that the item ticks repeat. In their
 * own header so that only their users carry the inlines. */

#include "game/types/ItemObject.h"

#include "game/types/KartDriver.h"
extern "C" {
}

/* Start fading the sprite in: transparent now, alpha animated from here. */
static inline void Item_BeginFadeIn(ItemObject *item)
{
    item->sprite.animated = 1;
    item->sprite.alpha = 0.0f;
}

/* Put the sprite back on its matrix source and start fading it in. */
static inline void Item_ShowFadingIn(ItemObject *item)
{
    item->sprite.SetMatrixSourceEnabled(1);
    Item_BeginFadeIn(item);
}

/* Hide the sprite while the race is seen from `kart`'s driver seat (the
 * first-person view), show it otherwise. */
static inline void Item_HideInFirstPerson(ItemObject *item, struct KartDriver *kart)
{
    if (kart->IsFirstPersonViewer() != 0) {
        item->sprite.animated = 0;
    } else {
        item->sprite.animated = 1;
    }
}

/* Fades the sprite in by rate, up to opaque. */
inline void ItemObject::FadeIn(float rate) {
    sprite.alpha += rate;
    if (1.0f < sprite.alpha) sprite.alpha = 1.0f;
}

#endif /* GAME_ITEMSPRITEINLINE_H */
