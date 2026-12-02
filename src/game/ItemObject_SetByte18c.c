#include "game/types/ItemObject.h"

/* work + 0xA0 (0x18C) is the kind's hold / free flag: pendingFree in
 * ItemObject_Tick_AwaitInitThenFree, armed in BombItem_Tick. */
void ItemObject_SetByte18c(ItemObject *item, int value)
{
    if (item == 0) {
        return;
    }
    item->work[0x18C - 0xEC] = value;
}
