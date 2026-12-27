/* ---- ItemAlias.c ---- */
/* g_itemAliasTable: 0x9B entries, each 0xC bytes (3 ints).
 *   +0x0: src item id
 *   +0x4: remap (hit context) id
 *   +0x8: dest item id
 */
#include "game/ItemClassTable.h"

/* ---- ItemAliasTable_LookupSlotIndex.c ---- */
#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

#include "game/ItemClassTable.h"

/* ---- ItemTable_PopulateAliasedSlots.c ---- */
/* ItemTable_PopulateAliasedSlots (0x800D76E8): copies the class entry of
 * each alias source into item ids 0x9F..0x114, then fills the fixed extra
 * slots 0x109..0x114 from their base items. */

#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"
#include "game/types/size_t.h"

#include "game/types/mem_fns.h"



struct ItemObject;

/* Defined further down. ItemAlias.h declares the slot lookup with the
 * callers' unsigned char view, so this file cannot include it. */
int ItemAlias_DestToSource(int destId, unsigned char *foundOut);
int ItemAliasTable_LookupSlotIndex(int id);

/* The functions, written last first: with -inline deferred the compiler emits
 * them in reverse order, and inlines the ones defined further down. */

void ItemTable_PopulateAliasedSlots(void)
{
    int id;

    for (id = 0x9F; id < 0x115; id++) {
        signed char found;
        int src = ItemAlias_DestToSource(id, (unsigned char *)&found);
        if (found) {
            memcpy(&g_itemClassTable[id], &g_itemClassTable[src], sizeof(ItemClassRow));
        }
    }
    memcpy(&g_itemClassTable[0x109], &g_itemClassTable[0x4F], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10A], &g_itemClassTable[0x53], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10B], &g_itemClassTable[0x65], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10C], &g_itemClassTable[0x4B], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10D], &g_itemClassTable[0x57], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10E], &g_itemClassTable[0x45], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10F], &g_itemClassTable[0x70], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x110], &g_itemClassTable[0x67], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x111], &g_itemClassTable[0x66], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x112], &g_itemClassTable[0x62], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x113], &g_itemClassTable[0x68], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x114], &g_itemClassTable[0x63], sizeof(ItemClassRow));
    g_itemClassTable[0x115].category = -1;
}

ItemClassRow *GetItemDataEntry(int id)
{
    return &g_itemClassTable[id];
}


unsigned char ItemClass_IsSelectable(int id)
{
    return g_itemClassTable[id].selectable;
}


unsigned char ItemClass_GetCategory(int id)
{
    return g_itemClassTable[id].category;
}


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


static inline int ItemAlias_SourceAtIndex(int i) {
    if (i >= 0x9b) {
        return 0;
    }
    return g_itemAliasTable[i].source;
}

int ItemAlias_HitRemapLookup(int srcId) {
    return ItemAlias_SourceAtIndex(ItemAliasTable_LookupSlotIndex(srcId));
}


int ItemAlias_DestToSource(int destId, unsigned char *foundOut) {
    int i;
    for (i = 0; i < 0x9b; i++) {
        if (destId == g_itemAliasTable[i].flags) {
            if (foundOut != 0) {
                *foundOut = 1;
            }
            return g_itemAliasTable[i].source;
        }
    }
    if (foundOut != 0) {
        *foundOut = 0;
    }
    return destId;
}


int ItemAlias_SourceToDest(int srcId) {
    int i;
    for (i = 0; i < 0x9b; i++) {
        if (srcId == g_itemAliasTable[i].source) {
            return g_itemAliasTable[i].flags;
        }
    }
    return 0;
}


void ItemObject_NullTick(struct ItemObject *self) {
}
