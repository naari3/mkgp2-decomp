/* g_itemAliasTable: 0x9B entries, each 0xC bytes (3 ints).
 *   +0x0: src item id
 *   +0x4: remap (hit context) id
 *   +0x8: dest item id
 */
#include "game/GameIds.h"
#include "game/ItemClassTable.h"

#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

#include "game/types/size_t.h"

#include "game/types/mem_fns.h"
#include "game/ItemAlias.h"

struct ItemObject;

/* The functions, written last first: with -inline deferred the compiler emits
 * them in reverse order, and inlines the ones defined further down. */

/* ItemTable_PopulateAliasedSlots: copies the class entry of each alias
 * source into item ids 0x9F..0x114, then fills the fixed extra slots
 * 0x109..0x114 from the hit forms (ItemObject_CreateSpecial spawns 0x10E as
 * an aliased ITEM_HONOO_NO_MOTO_HIT). */
void ItemTable_PopulateAliasedSlots() {
    int id;

    for (id = 0x9F; id < 0x115; id++) {
        signed char found;
        int src = ItemAlias_DestToSource(id, &found);
        if (found) {
            memcpy(&g_itemClassTable[id], &g_itemClassTable[src], sizeof(ItemClassRow));
        }
    }
    memcpy(&g_itemClassTable[0x109], &g_itemClassTable[ITEM_TATUMAKI_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10A], &g_itemClassTable[ITEM_HIGH_BEAM_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10B], &g_itemClassTable[ITEM_ENRAKU_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10C], &g_itemClassTable[ITEM_NEBANEBA_OIL_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10D], &g_itemClassTable[ITEM_PAKKUN_FLOWER_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10E], &g_itemClassTable[ITEM_HONOO_NO_MOTO_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x10F], &g_itemClassTable[ITEM_KILLER_2_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x110], &g_itemClassTable[ITEM_ONARA_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x111], &g_itemClassTable[ITEM_KINOKO_NO_KONA_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x112], &g_itemClassTable[ITEM_RARRY_X_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x113], &g_itemClassTable[ITEM_BIKUURI_BALL_HIT], sizeof(ItemClassRow));
    memcpy(&g_itemClassTable[0x114], &g_itemClassTable[ITEM_BOMB_EXPLOSION], sizeof(ItemClassRow));
    g_itemClassTable[0x115].category = -1;
}

ItemClassRow *GetItemDataEntry(int id) {
    return &g_itemClassTable[id];
}

unsigned char ItemClass_IsSelectable(int id) {
    return g_itemClassTable[id].selectable;
}

signed char ItemClass_GetCategory(int id) {
    return g_itemClassTable[id].category;
}

int ItemAliasTable_LookupSlotIndex(int id) {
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

/* ItemAlias_FindSource out of line: the item whose alias id is destId. */
int ItemAlias_DestToSource(int destId, signed char *foundOut) {
    int i;
    for (i = 0; i < 0x9b; i++) {
        if (destId == g_itemAliasTable[i].alias) {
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

/* The alias id of item srcId, or 0. */
int ItemAlias_SourceToDest(int srcId) {
    int i;
    for (i = 0; i < 0x9b; i++) {
        if (srcId == g_itemAliasTable[i].source) {
            return g_itemAliasTable[i].alias;
        }
    }
    return 0;
}

void ItemObject_NullTick(ItemObject *self) {}
