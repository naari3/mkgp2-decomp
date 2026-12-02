/* An active slot releases its item unless kind 0x51 manages its own lifetime. */
#include "game/ItemObjectAccess.h"
#include "game/types/ISESlot.h"

#pragma exceptions on
int ISESlot_Deactivate(ISESlot *slot) {
    if (slot->active == 0) {
        return 0;
    }
    if (slot->typeId != 0x51 && slot->item != 0) {
        ItemObject_SetByte18c(slot->item, 2);
    }
    slot->item = 0;
    slot->active = 0;
    return 1;
}
#pragma exceptions reset
