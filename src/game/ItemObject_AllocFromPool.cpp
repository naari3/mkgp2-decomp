#include "game/ItemObjectPool.h"

extern "C" ItemObject *ItemObject_AllocFromPool(void (*tick)(ItemObject *))
{
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}
