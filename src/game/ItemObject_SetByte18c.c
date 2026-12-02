#include "game/ItemObjectAccess.h"
#include "game/types/ItemObject.h"

/* Item kinds interpret this launch state as armed or pending release. */
void ItemObject_SetByte18c(ItemObject *item, int value)
{
    if (item == 0) {
        return;
    }
    item->common.launch = value;
}
