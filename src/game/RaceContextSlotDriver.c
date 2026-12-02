#include "game/types/RaceContextSlot.h"

extern const float lbl_806D4898;

static inline unsigned int Slot_IsAlive(RaceContextSlot* slot)
{
    return slot->type != -1;
}

static inline void Slot_InitDriver(RaceContextSlot* slots, int index, int type,
                                  int id, float (*srcMtx)[3][4], struct KartDriver* ownerKart,
                                  int driverIndex)
{
    RaceContextSlot* slot = &slots[index];
    if (Slot_IsAlive(slot) != 1) {
        slot->type = type;
        slot->id = id;
        slot->srcMtx = srcMtx;
        slot->srcPos = 0;
        slot->item = 0;
        slot->driverIndex = driverIndex;
        slot->ownerIndex = -1;
        slot->ownerLock = 0x30;
        slot->scale = lbl_806D4898;
        slot->targetSlot = 0;
        slot->ownerKart = ownerKart;
        slot->targetKart = 0;
    }
}

int RaceContextSlot_AllocDriver(RaceContextSlot* slots, int type, int id,
                                float (*srcMtx)[3][4], struct KartDriver* ownerKart,
                                int driverIndex)
{
    int index;
    for (index = 0; index < 128; index++) {
        if (slots[index].type == -1) {
            Slot_InitDriver(slots, index, type, id, srcMtx, ownerKart, driverIndex);
            return index;
        }
    }
    return -1;
}

static inline void Slot_Clear(RaceContextSlot* slot)
{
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

void RankingTable_Init(RaceContextSlot* slots)
{
    int index;
    for (index = 0; index < 128; index++) {
        Slot_Clear(&slots[index]);
    }
}
