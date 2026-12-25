#ifndef GAME_ITEMORBITINLINE_H
#define GAME_ITEMORBITINLINE_H

/* The setup steps of an item that circles back round the kart that hit
 * it or flies back to its owner. In their own header so that only their
 * users carry the inlines. */

#include "game/types/ItemObject.h"
#include "game/MathLib.h"

/* Stop the item, hide its shadow and keep its offset from the kart that
 * hit it in `anchor`. */
static inline void Item_BeginOrbitHitter(ItemObject *item, Vec *anchor)
{
    GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
    item->sprite.castShadow = 0;
    Vec3_Subtract_DestFirst(anchor, &item->position, &item->hitBy->position);
}

/* Stop the item, hide its shadow and start its way back to the owner's
 * hand: no progress yet, at the item's present scale. */
static inline void Item_BeginReturnToOwner(ItemObject *item, float *tether, float *tetherScale)
{
    GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
    item->sprite.castShadow = 0;
    *tether = 0.0f;
    *tetherScale = item->scale;
}

#endif /* GAME_ITEMORBITINLINE_H */
