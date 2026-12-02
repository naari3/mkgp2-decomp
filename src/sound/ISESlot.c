#include "game/types/ISESlot.h"

int ISESlot_StartCleanup(ISESlot *slot, int mode)
{
    if (slot->active == 0) {
        return 0;
    }
    slot->pending = 1;
    slot->state = mode;
    return 1;
}

unsigned char ISESlot_IsActive(ISESlot *slot)
{
    return slot->active;
}
