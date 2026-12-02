#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

extern ItemAliasEntry g_itemAliasTable[156];
extern ItemClassRow g_itemClassTable[278];

int ItemAliasTable_LookupSlotIndex(int id)
{
    int i;

    for (i = 0; i < 155; i++) {
        if (id == g_itemAliasTable[i].dest) {
            return i;
        }
    }
    return 0;
}

unsigned char ItemClass_GetFlagByte1(int id)
{
    return g_itemClassTable[id].flag1;
}

unsigned char ItemClass_GetFlagByte0(int id)
{
    return g_itemClassTable[id].flag0;
}

ItemClassRow *GetItemDataEntry(int id)
{
    return &g_itemClassTable[id];
}
