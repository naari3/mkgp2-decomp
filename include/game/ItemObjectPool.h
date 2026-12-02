#ifndef GAME_ITEMOBJECTPOOL_H
#define GAME_ITEMOBJECTPOOL_H

#include "game/types/ItemObjectManager.h"
#include "game/types/size_t.h"

#ifdef __cplusplus
extern "C" {
#endif
extern ItemObjectManager g_itemObjectManager;
extern int ItemObject_bss_806D14D0;
void *memset(void *, int, size_t);
void SpriteSlot_Destroy(SpriteSlot *slot);
#ifdef __cplusplus
}
#endif

static inline ItemObject *ItemPool_Alloc(void)
{
    int cursor = ItemObject_bss_806D14D0;
    int i;

    for (i = 0; i < 256; i++) {
        int index = (cursor + 1) % 256;
        if (g_itemObjectManager.slots[index].inUse == 0) {
            ItemObject *item = &g_itemObjectManager.slots[index];

            memset(item, 0, sizeof(*item));
            ItemObject_bss_806D14D0 = index;
            item->inUse = 1;
            return item;
        }
        cursor++;
    }
    return 0;
}

static inline ItemObject *ItemPool_SetTick(ItemObject *item, void (*tick)(ItemObject *))
{
    if (item == 0) {
        return 0;
    }
    item->tick = tick;
    return item;
}

static inline void ItemPool_Release(ItemObject *item)
{
    if (item != 0) {
        SpriteSlot_Destroy(&item->sprite);
        item->inUse = 0;
    }
}

#endif /* GAME_ITEMOBJECTPOOL_H */
