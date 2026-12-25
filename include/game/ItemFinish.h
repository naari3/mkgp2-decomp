#ifndef GAME_ITEMFINISH_H
#define GAME_ITEMFINISH_H

/* The end of an item object: its sprite stops animating and the object
 * is marked done, with the step back at setup; the item manager removes
 * done objects on its next pass. In its own header so that only its
 * users carry the inline. */

#include "game/types/ItemObject.h"

#ifdef __cplusplus
extern "C" {
#endif
void SpriteSlot_Container_Free(struct ItemObject *self);
#ifdef __cplusplus
}
#endif

static inline void Item_Finish(ItemObject *item)
{
    item->sprite.animated = 0;
    item->state = ITEM_STATE_DONE;
    item->step = ITEM_STEP_SETUP;
}

/* Fade the sprite out by `step`; once it is gone, end the object. */
static inline void Item_FadeOut(ItemObject *item, float step)
{
    item->sprite.alpha -= step;
    if (item->sprite.alpha < 0.0f) {
        Item_Finish(item);
    }
}

/* A held item that is let go of without being used: clear the pending
 * launch request (`*launch`, the holder's throw / drop / discard choice)
 * and end the object. */
static inline void Item_Discard(ItemObject *item, signed char *launch)
{
    *launch = 0;
    Item_Finish(item);
}

/* Free the item object held in `*slot` (a child or a carried item) and
 * clear the slot. */
static inline void Item_FreeAndClear(ItemObject **slot)
{
    SpriteSlot_Container_Free(*slot);
    *slot = 0;
}

#endif /* GAME_ITEMFINISH_H */
