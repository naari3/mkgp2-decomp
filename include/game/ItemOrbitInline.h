#ifndef GAME_ITEMORBITINLINE_H
#define GAME_ITEMORBITINLINE_H

/* The setup steps of an item that circles back round the kart that hit
 * it or flies back to its owner. In their own header so that only their
 * users carry the inlines. Item_StopNoShadow is also the first step of
 * other reactions. */

#include "game/types/ItemObject.h"
#include "game/MathLib.h"

/* Stop the item where it is and hide its shadow. */
inline void ItemObject::StopNoShadow()
{
    Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
    sprite.castShadow = 0;
}

/* Stop the item, hide its shadow and keep its offset from the kart that
 * hit it in `anchor`. */
inline void ItemObject::BeginOrbitHitter(Vec *anchor)
{
    StopNoShadow();
    Vec3_Subtract_DestFirst(anchor, &position, &hitBy->position);
}

/* Begin circling back round the hitter for `frames` frames, counted down
 * in `*timer`. */
inline void ItemObject::BeginOrbitHitterFor(Vec *anchor, unsigned int *timer, unsigned int frames)
{
    BeginOrbitHitter(anchor);
    *timer = frames;
}

/* Stop the item, hide its shadow and start its way back to the owner's
 * hand: no progress yet, at the item's present scale. */
inline void ItemObject::BeginReturnToOwner(float *tether, float *tetherScale)
{
    StopNoShadow();
    *tether = 0.0f;
    *tetherScale = scale;
}

#endif /* GAME_ITEMORBITINLINE_H */
