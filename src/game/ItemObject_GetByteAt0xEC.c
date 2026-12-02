#include "game/ItemObjectAccess.h"
#include "game/types/ItemObject.h"

unsigned char ItemObject_GetByteAt0xEC(ItemObject *item, int index) {
    if (item == 0) {
        return 0;
    }
    if (index < 0 || index > 3) {
        return 0;
    }
    return item->work[index];
}

void ItemObject_SetByteAt0xEC(ItemObject *item, int index, unsigned char value) {
    if (item == 0) {
        return;
    }
    if (index < 0 || index > 3) {
        return;
    }
    item->work[index] = value;
}

void ItemObject_SetField168(ItemObject *item, KartDriver *target) {
    if (item != 0) {
        item->common.homing = target;
    }
}

void ItemObject_SetPair180(ItemObject *item, int ownerSlot, KartDriver *owner) {
    if (item != 0) {
        item->common.ownerSlot = ownerSlot;
        item->common.driver = owner;
    }
}

float *ItemObject_GetPositionPtr(ItemObject *item) {
    if (item != 0) {
        return &item->position.x;
    }
    return 0;
}
