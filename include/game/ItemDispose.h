#ifndef GAME_ITEMDISPOSE_H
#define GAME_ITEMDISPOSE_H

/* What every item tick does in ITEM_STATE_DONE: the object gives its
 * place in the category budget back and frees its slot. In its own
 * header so that only its users carry the inline. */

#include "game/types/ItemObject.h"

#ifdef __cplusplus
extern "C" {
#endif
void ItemObject_DecrementCategoryBudget(struct ItemObject *self);
void ItemObject_FreeToPool(struct ItemObject *self);
#ifdef __cplusplus
}
#endif

static inline void Item_Dispose(ItemObject *item)
{
    ItemObject_DecrementCategoryBudget(item);
    ItemObject_FreeToPool(item);
}

#endif /* GAME_ITEMDISPOSE_H */
