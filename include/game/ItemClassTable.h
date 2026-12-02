#ifndef GAME_ITEMCLASSTABLE_H
#define GAME_ITEMCLASSTABLE_H

#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

#ifdef __cplusplus
extern "C" {
#endif
extern ItemClassRow g_itemClassTable[278];
extern ItemAliasEntry g_itemAliasTable[156];
ItemClassRow *GetItemDataEntry(int id);
ItemClassRow *GetItemDataEntry_Bounded(int id);
#ifdef __cplusplus
}
#endif

static inline ItemClassRow *ItemClass_LookupBounded(int id)
{
    if (id >= 0x115) {
        return 0;
    }
    return GetItemDataEntry(id);
}

#endif /* GAME_ITEMCLASSTABLE_H */
