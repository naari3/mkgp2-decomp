#include "game/types/RaceContextSlot.h"

extern float* ItemObject_GetPositionPtr(struct ItemObject* item);
extern const float lbl_806D4898;

static inline unsigned int Slot_IsAlive(RaceContextSlot* slot)
{
    return slot->type != -1;
}

int RaceContextSlot_Free(RaceContextSlot* slots, int index)
{
    RaceContextSlot* slot;
    if (index < 0 || index >= 128) {
        return index;
    }
    slot = &slots[index];
    if (Slot_IsAlive(slot) == 1) {
        slot->type = -1;
        slot->id = -1;
        slot->phase = 0;
        slot->modeTimer = 0;
        slot->srcMtx = 0;
        slot->driverIndex = 0;
        slot->word88 = 0;
        slot->word8C = 0;
        slot->target = -1;
        slot->index94 = -1;
    }
    return -1;
}

static inline void Slot_InitItem(RaceContextSlot* slots, int index, int id,
                                struct ItemObject* item, int ownerIndex,
                                struct KartDriver* ownerKart)
{
    struct Vec* position = (struct Vec*)ItemObject_GetPositionPtr(item);
    RaceContextSlot* slot = &slots[index];
    /* The external getter can invalidate the free-slot observation. */
    if (Slot_IsAlive(slot) != 1) {
        slot->type = 7;
        slot->id = id;
        slot->srcMtx = 0;
        slot->srcPos = position;
        slot->item = item;
        slot->driverIndex = -1;
        slot->ownerIndex = ownerIndex;
        slot->ownerLock = 0x30;
        slot->scale = lbl_806D4898;
        slot->targetSlot = 0;
        slot->ownerKart = ownerKart;
        slot->targetKart = 0;
    }
}

int RaceContextSlot_AllocItem(RaceContextSlot* slots, int id, struct ItemObject* item,
                              int ownerIndex, struct KartDriver* ownerKart)
{
    int index;
    for (index = 0; index < 128; index++) {
        if (slots[index].type == -1) {
            Slot_InitItem(slots, index, id, item, ownerIndex, ownerKart);
            return index;
        }
    }
    return -1;
}
