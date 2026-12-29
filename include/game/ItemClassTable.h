#ifndef GAME_ITEMCLASSTABLE_H
#define GAME_ITEMCLASSTABLE_H

#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

ItemClassRow *GetItemDataEntry_Bounded(int id);
extern "C" {
extern ItemClassRow g_itemClassTable[278];
enum { ITEM_ALIAS_ROWS = 155 }; /* the last row after them is empty */
extern ItemAliasEntry g_itemAliasTable[ITEM_ALIAS_ROWS + 1];
ItemClassRow *GetItemDataEntry(int id);
}

#endif /* GAME_ITEMCLASSTABLE_H */
