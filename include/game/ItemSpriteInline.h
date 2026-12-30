#ifndef GAME_ITEMSPRITEINLINE_H
#define GAME_ITEMSPRITEINLINE_H

/* Writes to an item object's sprite that the item ticks repeat. In their
 * own header so that only their users carry the inlines. */

#include "game/Item.h"
#include "game/types/ItemObject.h"

#include "game/types/KartDriver.h"

/* Start fading the sprite in: transparent now, alpha animated from here. */
inline void ItemObject::BeginFadeIn()
{
    sprite.animated = 1;
    sprite.alpha = 0.0f;
}

/* Put the sprite back on its matrix source and start fading it in. */
inline void ItemObject::ShowFadingIn()
{
    sprite.SetMatrixSourceEnabled(1);
    BeginFadeIn();
}

/* The same without starting the fade. */
inline void ItemObject::ShowTransparent()
{
    sprite.SetMatrixSourceEnabled(1);
    sprite.alpha = 0.0f;
}

/* Hide the sprite while the race is seen from `kart`'s driver seat (the
 * first-person view), show it otherwise. */
inline void ItemObject::HideInFirstPerson(struct KartDriver *kart)
{
    if (kart->IsFirstPersonViewer() != 0) {
        sprite.animated = 0;
    } else {
        sprite.animated = 1;
    }
}

/* Holds the item on its driver's hand joint while it fades in, out of sight
 * from the driver's own seat. */
inline void ItemObject::HoldOnHandJoint(struct KartDriver *&kart, float height, float yaw, float scale)
{
    Item_BuildLocalTransformFromHandJoint(height, yaw, scale, this, ITEMHOLD_FADE_IN);
    HideInFirstPerson(kart);
}

/* Fades the sprite in by rate, up to opaque. */
inline void ItemObject::FadeIn(float rate) {
    sprite.alpha += rate;
    if (1.0f < sprite.alpha) sprite.alpha = 1.0f;
}

#endif /* GAME_ITEMSPRITEINLINE_H */
