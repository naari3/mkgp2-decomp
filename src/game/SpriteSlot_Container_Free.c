#include "game/ItemObjectPool.h"

void SpriteSlot_Container_Free(ItemObject *item)
{
    if (item != 0) {
        ItemPool_Release(item);
    }
}
