/* Lookups in g_itemAliasTable (0x9B rows of ItemAliasEntry: an item, the
 * id it hits a kart as, and its alias id) and in the item class table. */
#include "game/GameIds.h"
#include "game/ItemClassTable.h"

#include "game/types/ItemClassRow.h"

#include "game/types/mem_fns.h"
#include "game/ItemAlias.h"

/* The functions, written last first: with -inline deferred the compiler emits
 * them in reverse order, and inlines the ones defined further down. */

/* Gives item id `alias` the class entry of `item`. */
static inline void ItemTable_CopyRow(int alias, int item) {
    memcpy(&g_itemClassTable[alias], &g_itemClassTable[item], sizeof(ItemClassRow));
}

/* Gives each alias id the class entry of the item it stands for, then the
 * aliases of the hit forms and the explosion theirs
 * (ItemObject_CreateSpecial spawns ITEM_HONOO_NO_MOTO_HIT's as an aliased
 * item). */
void ItemTable_PopulateAliasedSlots() {
    for (int id = ITEM_MIDORI_KOURA_ALIAS; id < ITEM_COUNT; id++) {
        signed char found;
        int src = ItemAlias_DestToSource(id, &found);
        if (found) {
            ItemTable_CopyRow(id, src);
        }
    }
    ItemTable_CopyRow(ITEM_TATUMAKI_HIT_ALIAS, ITEM_TATUMAKI_HIT);
    ItemTable_CopyRow(ITEM_HIGH_BEAM_HIT_ALIAS, ITEM_HIGH_BEAM_HIT);
    ItemTable_CopyRow(ITEM_ENRAKU_HIT_ALIAS, ITEM_ENRAKU_HIT);
    ItemTable_CopyRow(ITEM_NEBANEBA_OIL_HIT_ALIAS, ITEM_NEBANEBA_OIL_HIT);
    ItemTable_CopyRow(ITEM_PAKKUN_FLOWER_HIT_ALIAS, ITEM_PAKKUN_FLOWER_HIT);
    ItemTable_CopyRow(ITEM_HONOO_NO_MOTO_HIT_ALIAS, ITEM_HONOO_NO_MOTO_HIT);
    ItemTable_CopyRow(ITEM_KILLER_2_HIT_ALIAS, ITEM_KILLER_2_HIT);
    ItemTable_CopyRow(ITEM_ONARA_HIT_ALIAS, ITEM_ONARA_HIT);
    ItemTable_CopyRow(ITEM_KINOKO_NO_KONA_HIT_ALIAS, ITEM_KINOKO_NO_KONA_HIT);
    ItemTable_CopyRow(ITEM_RARRY_X_HIT_ALIAS, ITEM_RARRY_X_HIT);
    ItemTable_CopyRow(ITEM_BIKUURI_BALL_HIT_ALIAS, ITEM_BIKUURI_BALL_HIT);
    ItemTable_CopyRow(ITEM_BOMB_EXPLOSION_ALIAS, ITEM_BOMB_EXPLOSION);
    g_itemClassTable[ITEM_COUNT].category = -1;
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

/* The row whose hit id (dest) is id, or row 0. */
int ItemAliasTable_LookupSlotIndex(int id) {
    for (int i = 0; i < ITEM_ALIAS_ROWS; i++) {
        if (id == g_itemAliasTable[i].dest) {
            return i;
        }
    }
    return 0;
}

static int ItemAlias_SourceAtIndex(int i) {
    if (i >= ITEM_ALIAS_ROWS) {
        return 0;
    }
    return g_itemAliasTable[i].source;
}

/* The item whose hit id is hitId: the item an item-hit came from. */
int ItemAlias_HitRemapLookup(int hitId) {
    return ItemAlias_SourceAtIndex(ItemAliasTable_LookupSlotIndex(hitId));
}

/* ItemAlias_FindSource out of line: the item whose alias id is destId. */
int ItemAlias_DestToSource(int destId, signed char *foundOut) {
    for (int i = 0; i < ITEM_ALIAS_ROWS; i++) {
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
    for (int i = 0; i < ITEM_ALIAS_ROWS; i++) {
        if (srcId == g_itemAliasTable[i].source) {
            return g_itemAliasTable[i].alias;
        }
    }
    return 0;
}

void Item_Tick_Null(ItemObject *self) {}
