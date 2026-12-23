/* ---- ItemObject_NullTick.c ---- */
void ItemObject_NullTick(void) {
}

/* ---- ItemAlias.c ---- */
/* g_itemAliasTable: 0x9B entries, each 0xC bytes (3 ints).
 *   +0x0: src item id
 *   +0x4: remap (hit context) id
 *   +0x8: dest item id
 */
#include "game/types/ItemAliasEntry.h"

extern ItemAliasEntry g_itemAliasTable[156];

int ItemAlias_SourceToDest(int srcId) {
    ItemAliasEntry *p;
    int i;
    p = g_itemAliasTable;
    i = 0;
    for (;;) {
        int k;
        for (k = 0; k < 0x9b; k++) {
            if (srcId == p->source) {
                return g_itemAliasTable[i].flags;
            }
            p++;
            i += 1;
        }
        return 0;
    }
}

int ItemAlias_DestToSource(int destId, unsigned char *foundOut) {
    ItemAliasEntry *p;
    int i;
    p = g_itemAliasTable;
    i = 0;
    {
        int k;
        for (k = 0; k < 0x9b; k++) {
            if (destId == p->flags) {
                if (foundOut != 0) {
                    *foundOut = 1;
                }
                return g_itemAliasTable[i].source;
            }
            p++;
            i += 1;
        }
    }
    if (foundOut == 0) {
        return destId;
    }
    *foundOut = 0;
    return destId;
}

/* The index lookup uses slot zero as its fallback, like
 * ItemAliasTable_LookupSlotIndex. Keep it separate from indexed access. */
static inline int ItemAlias_FindHitIndex(int srcId) {
    int i;
    for (i = 0; i < 0x9b; i++) {
        if (srcId == g_itemAliasTable[i].dest) {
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
    return ItemAlias_SourceAtIndex(ItemAlias_FindHitIndex(srcId));
}

/* ---- ItemAliasTable_LookupSlotIndex.c ---- */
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

unsigned char ItemClass_GetCategory(int id)
{
    return g_itemClassTable[id].category;
}

unsigned char ItemClass_GetFlagByte0(int id)
{
    return g_itemClassTable[id].selectable;
}

ItemClassRow *GetItemDataEntry(int id)
{
    return &g_itemClassTable[id];
}

/* ---- ItemTable_PopulateAliasedSlots.c ---- */
#pragma push
#pragma exceptions on
/* ItemTable_PopulateAliasedSlots (0x800D76E8): copies the class entry of
 * each alias source into item ids 0x9F..0x114, then fills the fixed extra
 * slots 0x109..0x114 from their base items. */

#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"
#include "game/types/size_t.h"

extern ItemAliasEntry g_itemAliasTable[156];
extern ItemClassRow g_itemClassTable[278];
extern void *memcpy(void *dst, const void *src, size_t n);

static inline int ItemAlias_FindSource(int id, signed char *found)
{
    int i;

    for (i = 0; i < 155; i++) {
        if (id == g_itemAliasTable[i].flags) {
            if (found) {
                *found = 1;
            }
            return g_itemAliasTable[i].source;
        }
    }
    if (found) {
        *found = 0;
    }
    return id;
}

void ItemTable_PopulateAliasedSlots(void)
{
    int id;

    for (id = 0x9F; id < 0x115; id++) {
        signed char found;
        int src = ItemAlias_FindSource(id, &found);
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
#pragma pop
