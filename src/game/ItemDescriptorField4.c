extern int ItemAlias_DestToSource(unsigned int itemDestId, void *aliasOut);
extern unsigned int g_itemIdToIndexTable[0x148];

#include "game/types/ItemDescriptor.h"

extern struct ItemDescriptor g_itemDescriptors[];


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

