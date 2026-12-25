#ifndef GAME_ITEMORBITINLINE_H
#define GAME_ITEMORBITINLINE_H

/* The setup steps of an item that circles back round the kart that hit
 * it or flies back to its owner. In their own header so that only their
 * users carry the inlines. Item_StopNoShadow is also the first step of
 * other reactions. */

#include "game/types/ItemObject.h"
#include "game/MathLib.h"

/* Stop the item where it is and hide its shadow. */
static inline void Item_StopNoShadow(ItemObject *item)
{
    GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
    item->sprite.castShadow = 0;
}

/* Stop the item, hide its shadow and keep its offset from the kart that
 * hit it in `anchor`. */
static inline void Item_BeginOrbitHitter(ItemObject *item, Vec *anchor)
{
    Item_StopNoShadow(item);
    Vec3_Subtract_DestFirst(anchor, &item->position, &item->hitBy->position);
}

/* Begin circling back round the hitter for `frames` frames, counted down
 * in `*timer`. */
static inline void Item_BeginOrbitHitterFor(ItemObject *item, Vec *anchor, unsigned int *timer, unsigned int frames)
{
    Item_BeginOrbitHitter(item, anchor);
    *timer = frames;
}

/* Stop the item, hide its shadow and start its way back to the owner's
 * hand: no progress yet, at the item's present scale. */
static inline void Item_BeginReturnToOwner(ItemObject *item, float *tether, float *tetherScale)
{
    Item_StopNoShadow(item);
    *tether = 0.0f;
    *tetherScale = item->scale;
}

#endif /* GAME_ITEMORBITINLINE_H */
