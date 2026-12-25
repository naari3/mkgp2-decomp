#ifndef GAME_ITEMLAUNCHINLINE_H
#define GAME_ITEMLAUNCHINLINE_H

/* Throwing an item off the kart that holds it. In its own header so that
 * only its users carry the inline. */

#include "game/types/ItemObject.h"
#include "game/ItemStateInline.h"

#ifdef __cplusplus
extern "C" {
#endif
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, signed char enabled);
void Item_InitLaunchFromKart(float distance, float bend, ItemObject *self, const Vec *origin);
#ifdef __cplusplus
}
#endif

/* Take the sprite off the kart's matrix and launch the item `distance`
 * ahead, bent by `bend`, from `origin` (0: the kart). */
static inline void Item_DetachAndLaunch(ItemObject *item, float distance, float bend, const Vec *origin)
{
    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
    Item_InitLaunchFromKart(distance, bend, item, origin);
}

/* The holder chose to throw: show the sprite, clear the request
 * (`*launch`), launch the item and go on to the next step. */
static inline void Item_Throw(ItemObject *item, signed char *launch, float distance, float bend, const Vec *origin)
{
    item->sprite.animated = 1;
    *launch = 0;
    Item_DetachAndLaunch(item, distance, bend, origin);
    Item_NextStep(item);
}

#endif /* GAME_ITEMLAUNCHINLINE_H */
