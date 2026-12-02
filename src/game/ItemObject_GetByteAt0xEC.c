#include "game/types/ItemObject.h"

/* the start of the work area as these generic setters see it */
typedef struct ItemLinkWork {
    unsigned char bytes[4];     /* 0xEC */
    unsigned char pad04[0x78];
    int field168;               /* 0x168 */
    unsigned char pad80[0x14];
    int pair180[2];             /* 0x180 */
} ItemLinkWork;

unsigned char ItemObject_GetByteAt0xEC(ItemObject *item, int index) {
    if (item == 0) {
        return 0;
    }
    if (index < 0 || index > 3) {
        return 0;
    }
    return ((ItemLinkWork *)item->work)->bytes[index];
}

void ItemObject_SetByteAt0xEC(ItemObject *item, int index, unsigned char value) {
    if (item == 0) {
        return;
    }
    if (index < 0 || index > 3) {
        return;
    }
    ((ItemLinkWork *)item->work)->bytes[index] = value;
}

void ItemObject_SetField168(ItemObject *item, int value) {
    if (item != 0) {
        ((ItemLinkWork *)item->work)->field168 = value;
    }
}

void ItemObject_SetPair180(ItemObject *item, int a, int b) {
    if (item != 0) {
        ((ItemLinkWork *)item->work)->pair180[0] = a;
        ((ItemLinkWork *)item->work)->pair180[1] = b;
    }
}

float *ItemObject_GetPositionPtr(ItemObject *item) {
    if (item != 0) {
        return &item->position.x;
    }
    return 0;
}
