#ifndef GAME_ITEMDISPOSE_H
#define GAME_ITEMDISPOSE_H

/* What every item tick does in ITEM_STATE_DONE: the object gives its
 * place in the category budget back and frees its slot. In its own
 * header so that only its users carry the inline. */

#include "game/types/ItemObject.h"

inline void ItemObject::Dispose()
{
    DecrementCategoryBudget();
    FreeToPool();
}

#endif /* GAME_ITEMDISPOSE_H */
