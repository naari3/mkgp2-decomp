#ifndef GAME_ITEMPLACESPRITE_H
#define GAME_ITEMPLACESPRITE_H

/* The sprite placement that ends many item ticks. Apart from
 * game/ItemSpriteInline.h because it needs game/SpriteSlot.h, which
 * some item units cannot take beside their own declarations. */

#include "game/types/ItemObject.h"
#include "game/SpriteSlot.h"

/* Place the sprite at the item's position and rotation, at its scale. */
static inline void Item_PlaceSprite(ItemObject *item)
{
    Vec rot = item->rotation;
    Vec pos = item->position;
    SpriteSlot_SetTransform(&item->sprite, &pos, &rot, item->scale);
}

#endif /* GAME_ITEMPLACESPRITE_H */
