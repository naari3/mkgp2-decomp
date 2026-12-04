/*
 * Item table accessors @ 0x8023D8F8..0x8023DCEC: the resource .dat path,
 * the localized texts and names, and the ItemDescriptor fields, all looked
 * up by item id. One unit; every function has an extab entry.
 */
#include "game/types/ItemDescriptor.h"

extern int ItemAlias_DestToSource(int destId, unsigned char *foundOut);
extern int isJapanese(void);
extern unsigned int g_itemIdToIndexTable[0x148];
extern struct ItemDescriptor g_itemDescriptors[];
/* Two entry points to ItemRes_LookupDatPathByKey: the item resource .dat
 * path for a key. */
extern const char *ItemRes_LookupDatPathByKey(int key);

const char *ItemRes_GetDatPathByKey(int key) {
    return ItemRes_LookupDatPathByKey(key);
}

const char *ItemRes_LookupByKey_Thunk(int key) {
    return ItemRes_LookupDatPathByKey(key);
}

/* Localized asset rows contain three variant pointers (12-byte stride).
 * Alias lookup writes a byte flag; its returned word selects the index table.
 */
extern const char *ItemAliasLocalizedVariant_rodata_803DFF74[][3];
extern const char *ItemAliasLocalizedVariant_rodata_803E3868[][3];

const char *Item_GetLocalizedVariantText(int id, int variant) {
    int index;
    unsigned char aliasScratch[8];

    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, aliasScratch)];
    }
    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isJapanese() == 0) {
        return ItemAliasLocalizedVariant_rodata_803DFF74[index][variant];
    } else {
        return ItemAliasLocalizedVariant_rodata_803E3868[index][variant];
    }
}

/* Localized asset rows contain three variant pointers (12-byte stride).
 * Alias lookup writes a byte flag; its returned word selects the index table.
 */
extern const char *g_itemAssetTable_EN[][3];
extern const char *g_itemAssetTable_JP[][3];

const char *Item_GetLocalizedAsset(int id, int variant) {
    int index;
    unsigned char aliasScratch[8];

    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, aliasScratch)];
    }
    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isJapanese() == 0) {
        return g_itemAssetTable_EN[index][variant];
    } else {
        return g_itemAssetTable_JP[index][variant];
    }
}

extern const char *ItemLocalizedName_rodata_803DE9AC[];
extern const char *ItemLocalizedName_rodata_803E2914[];

const char *Item_GetLocalizedName(int id) {
    int index;
    if (id < 0 || id >= 0x147) index = 0x146;
    else index = g_itemIdToIndexTable[id];
    if (isJapanese() == 0) return ItemLocalizedName_rodata_803DE9AC[index];
    else return ItemLocalizedName_rodata_803E2914[index];
}

/*
 * Item descriptor field accessors (paired).
 *
 *   Item_GetDescriptorFieldC @ 0x8023DB24 (size 0x64)
 *   Item_GetDescriptorField8 @ 0x8023DB88 (size 0x64)
 *
 * Both clamp itemDestId to [0..0x146], else fall back to sentinel index
 * 0x146.  In-range ids are routed through ItemAlias_DestToSource (with an
 * 8-byte alias scratch buffer on the stack) and then indexed into
 * g_itemIdToIndexTable[0x804EB6B0] to obtain a slot index into the global
 * ItemDescriptor array at 0x803DC530 (stride 0x10).
 *
 * The two fns differ only by which struct field they fetch
 * (Item_GetDescriptorFieldC -> field_C, Item_GetDescriptorField8 ->
 * tier).
 */





unsigned int Item_GetDescriptorFieldC(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[8];

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].field_C;
}

unsigned int Item_GetDescriptorField8(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[8];

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].tier;
}





unsigned int Item_GetResourceId(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[8];

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].resourceId;
}

/*
 * Item descriptor field accessor (nameMsgId / field_0 variant).
 *
 *   Item_GetDescriptorField0 @ 0x8023DC50 (size 0x9C)
 *
 * Clamps itemDestId to [0..0x146] (sentinel index 0x146 on out-of-range).
 * In-range ids are routed through ItemAlias_DestToSource (with a 16-byte
 * alias scratch buffer on the stack -- larger than the sibling
 * Item_GetDescriptorFieldC/Field8's 8-byte buf), then indexed into
 * g_itemIdToIndexTable to obtain a slot index into the global
 * ItemDescriptor array at 0x803DC530 (stride 0x10).
 *
 * Unlike the FieldC/Field8 pair this fn also takes an `outAliasByte`
 * out-param: when non-NULL it is pre-cleared to 0, then (only if
 * itemDestId != 0) overwritten with aliasScratch[0] -- the per-alias
 * flag byte set by ItemAlias_DestToSource. The id==0 short-circuit
 * leaves *outAliasByte at the pre-cleared 0.
 *
 * Returns ItemDescriptor[descriptorIdx].nameMsgId (field_0).
 */





unsigned int Item_GetDescriptorField0(unsigned int itemDestId, unsigned char *outAliasByte) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[16];

    if (outAliasByte != 0) {
        *outAliasByte = 0;
    }
    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        if ((outAliasByte != 0) && ((int)itemDestId != 0)) {
            *outAliasByte = aliasScratch[0];
        }
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].nameMsgId;
}
