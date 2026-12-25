#ifndef GAME_ITEMPLACESPRITE_H
#define GAME_ITEMPLACESPRITE_H

/* The sprite placement that ends many item ticks. In its own header so
 * that only its users carry the inline. */

#include "game/types/ItemObject.h"

struct SpriteSlot;
#ifdef __cplusplus
extern "C" {
#endif
void SpriteSlot_SetTransform(struct SpriteSlot *slot, const struct Vec *pos, const struct Vec *rot, float scale);
#ifdef __cplusplus
}
#endif

/* Place the sprite at the item's position and rotation, at its scale. */
static inline void Item_PlaceSprite(ItemObject *item)
{
    Vec rot = item->rotation;
    Vec pos = item->position;
    SpriteSlot_SetTransform(&item->sprite, &pos, &rot, item->scale);
}

/* The same, through the caller's `pos` and `rot` (the ticks whose
 * frame keeps the copies in their own locals). */
static inline void Item_PlaceSpriteVia(ItemObject *item, Vec *pos, Vec *rot)
{
    *rot = item->rotation;
    *pos = item->position;
    SpriteSlot_SetTransform(&item->sprite, pos, rot, item->scale);
}

#endif /* GAME_ITEMPLACESPRITE_H */
