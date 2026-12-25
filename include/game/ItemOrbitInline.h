#ifndef GAME_ITEMORBITINLINE_H
#define GAME_ITEMORBITINLINE_H

/* The setup step of an item that circles back round the kart that hit
 * it. In its own header so that only its users carry the inline. */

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

#endif /* GAME_ITEMORBITINLINE_H */
