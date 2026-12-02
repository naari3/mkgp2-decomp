#include "game/ItemObjectAccess.h"
#include "game/types/ISESlot.h"
#include "game/types/KartDriver.h"

extern int g_gameMode;

int ISESlot_TickIfActiveNotBattle6(ISESlot *slot, KartDriver *target, KartDriver *kart) {
    if (!slot->active) {
        return 0;
    }
    if (kart != 0 && kart->slot == 6 && g_gameMode == 2) {
        return 0;
    }
    if (slot->item != 0) {
        ItemObject_SetField168(slot->item, target);
    }
    return 1;
}
