/* Forward an equipment-slot command to the bound item's work bytes. */
#include "game/ItemObjectAccess.h"
#include "game/types/ISESlot.h"

#pragma exceptions on
int ISESlot_StopEffect(ISESlot *self, int idx, unsigned char value) {
    struct ItemObject *item;
    if (self->active == 0) {
        return 0;
    }
    item = self->item;
    if (item != 0) {
        ItemObject_SetByteAt0xEC(item, idx, value);
    }
    return 1;
}
#pragma exceptions reset
