#include "game/ItemObjectAccess.h"
#include "game/types/ISESlot.h"

extern struct ItemObject *ItemObject_SpawnWithAlias(int id, int alias);

static inline int remap_item(int id) {
    int result = id;

    if (id == 0x7B) {
        result = 0x3D;
    } else if (id == 0x7C) {
        result = 0x32;
    } else if (id == 0x7D) {
        result = 0x17;
    } else if (id == 0x7E) {
        result = 0x50;
    } else if (id == 0x7F) {
        result = 0x39;
    } else if (id == 0x80) {
        result = 0x40;
    } else if (id == 0x81) {
        result = 0x2B;
    } else if (id == 0x82) {
        result = 0x46;
    } else if (id == 0x83) {
        result = 0x5D;
    } else if (id == 0x84) {
        result = 0x2D;
    } else if (id == 0x85) {
        result = 0x55;
    } else if (id == 0x86) {
        result = 0x4E;
    } else if (id == 0x87) {
        result = 0x3E;
    }
    return result;
}

#pragma exceptions on
void ItemSpawner_TimedRemapAndSpawn(ISESlot *slot) {
    int itemId;

    slot->timer += 1.0f;
    if (slot->timer <= 10.0f) {
        return;
    }
    itemId = slot->typeId;
    {
        int id = remap_item(itemId);

        slot->timer = 0.0f;
        slot->item = ItemObject_SpawnWithAlias(id, 0xFF);
        ItemObject_SetPair180(slot->item, slot->kartIdx, slot->owner);
        slot->subState++;
    }
}

#pragma exceptions reset
