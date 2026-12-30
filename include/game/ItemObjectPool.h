#ifndef GAME_ITEMOBJECTPOOL_H
#define GAME_ITEMOBJECTPOOL_H

#include "game/types/ItemObjectManager.h"
#include "game/types/mem_fns.h"

extern "C" {
extern ItemObjectManager g_itemObjectManager;
extern int g_itemPoolCursor;
}

static inline ItemObject *ItemPool_Alloc(void)
{
    int cursor = g_itemPoolCursor;

    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        int index = (cursor + 1) % ITEM_OBJECT_SLOTS;
        if (g_itemObjectManager.slots[index].inUse == 0) {
            ItemObject *item = &g_itemObjectManager.slots[index];

            memset(item, 0, sizeof(*item));
            g_itemPoolCursor = index;
            item->inUse = 1;
            return item;
        }
        cursor++;
    }
    return 0;
}

static inline ItemObject *ItemPool_SetTick(ItemObject *self, void (*tick)(ItemObject *))
{
    if (self == 0) {
        return 0;
    }
    self->tick = tick;
    return self;
}

static inline void ItemPool_Release(ItemObject *self)
{
    if (self != 0) {
        self->sprite.Destroy();
        self->inUse = 0;
    }
}

#endif /* GAME_ITEMOBJECTPOOL_H */
