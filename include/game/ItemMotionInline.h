#ifndef GAME_ITEMMOTIONINLINE_H
#define GAME_ITEMMOTIONINLINE_H

/* Changes to an item object's velocity that the item ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/ItemObject.h"

/* Throw the item up (it was hit): a fixed upward speed, and the ground
 * speed cut to `keep` of what it was. */
static inline void Item_PopUp(ItemObject *item, float keep)
{
    item->velocity.y = 2.0f;
    item->velocity.x *= keep;
    item->velocity.z *= keep;
}

#endif /* GAME_ITEMMOTIONINLINE_H */
