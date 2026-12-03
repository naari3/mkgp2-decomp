// Ownership-dependent item aliases. Tables remain owned by the original data TU.
struct AliasRow { int source; int ownedIndex; int result; };
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
extern "C" {
extern int Items_rodata_803159B8[60];
extern AliasRow Items_rodata_80315AA8[104];
extern int *g_variantItemTables[6];
extern PlayerData g_playerData;
int ItemAlias_DestToSource(int, unsigned char*);
}
static inline int OwnedAlias(LegacyCardData* self, const AliasRow* row, int item) {
    if (row->source == item && self->getItemList[row->ownedIndex] == 1) return row->result;
    return -1;
}
static inline int Resolve(LegacyCardData* self, int slot) {
    if (slot < 0 || (unsigned int)slot >= 60) return 0;
    const AliasRow* row;
    int item = Items_rodata_803159B8[slot];
    int i;
    if (item >= 0x115 && item <= 0x11A) {
        item -= 0x115;
        item = g_variantItemTables[item][g_playerData.variant];
    }
    row = Items_rodata_80315AA8;
    for (i = 0; i < 104; ++i) {
        int alias = OwnedAlias(self, row, item);
        if (alias >= 0) { item = alias; break; }
        ++row;
    }
    return item;
}
extern "C" int Items_ResolveOwnedAlias(LegacyCardData* self, int slot) {
    if (slot < 0 || (unsigned int)slot >= 60) return 0;
    int item = Items_rodata_803159B8[slot];
    int i;
    if (item >= 0x115 && item <= 0x11A) {
        item -= 0x115;
        item = g_variantItemTables[item][g_playerData.variant];
    }
    for (i = 0; i < 104; ++i) {
        int alias = OwnedAlias(self, &Items_rodata_80315AA8[i], item);
        if (alias >= 0) { item = alias; break; }
    }
    return item;
}
extern "C" unsigned char Items_PlayerOwnsAnyAlias(LegacyCardData* self, int wanted, unsigned char aliasMode) {
    signed char wantedFlag = 0;
    int wantedSource = ItemAlias_DestToSource((unsigned char)wanted, (unsigned char*)&wantedFlag);
    for (int i = 0; i < 60; ++i) {
        if (self->items[i] == 1) {
            int resolved = Resolve(self, i);
            unsigned char found = 0;
            if (0 == aliasMode) { if (wanted == resolved) found = 1; }
            else {
                signed char resolvedFlag = 0;
                int source = ItemAlias_DestToSource((unsigned char)resolved, (unsigned char*)&resolvedFlag);
                if (source == wantedSource) {
                    if (1 == resolvedFlag && (signed char)wantedFlag == 0) found = 1;
                    else if ((signed char)resolvedFlag == 0 && (signed char)0 == wantedFlag) found = 1;
                    else if ((signed char)1 == resolvedFlag && wantedFlag == 1) found = 1;
                }
                if (0x3F == wanted && 0x3D == source) found = 1;
                if (0x3A == wanted && source == 0x39) found = 1;
                if (0x33 == wanted && 0x32 == source) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}
