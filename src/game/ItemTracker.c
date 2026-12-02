/* Acquire, phase and release an item's slot in the race contact registry. */
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int index);
extern int RaceContextSlot_Free(RaceContextSlot *slots, int index);
extern int RaceContextSlot_AllocItem(RaceContextSlot *slots, int id, ItemObject *item,
                                    int ownerIndex, KartDriver *ownerKart);

#pragma exceptions on

KartDriver *ItemTracker_GetTargetKart(ItemObject *self) {
    int slot;

    if (self == 0) {
        return 0;
    }
    if (self->common.contactState == 0) {
        return 0;
    }
    slot = self->common.contactSlot;
    if (slot == -1) {
        return 0;
    }
    return RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->targetKart;
}

void ItemTracker_SetTrackPhase(ItemObject *self, int enable) {
    int slot;
    int phase;

    if (self == 0) {
        return;
    }
    if (self->common.contactState == 0) {
        return;
    }
    slot = self->common.contactSlot;
    if (slot == -1) {
        return;
    }
    if (enable != 0) {
        phase = 0;
        RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->phase = phase;
    } else {
        phase = 3;
        RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->phase = phase;
    }
    if (enable != 0) {
        self->common.contactState = 1;
    } else {
        self->common.contactState = -1;
    }
    if (enable != 0) {
        self->common.hitCooldown = 300;
    }
}

void ItemTracker_ReleaseLock(ItemObject *self) {
    int slot;

    if (self == 0) {
        return;
    }
    if (self->common.contactState == 0) {
        return;
    }
    slot = self->common.contactSlot;
    if (slot != -1) {
        RaceContextSlot_Free(GetRaceContextPtr(), slot);
    }
    self->common.contactSlot = -1;
    self->common.contactState = 0;
}

void ItemTracker_AcquireLock(ItemObject *self) {
    int slot;
    int phase;

    if (self == 0) {
        return;
    }
    switch (self->kind) {
    case 0x2B:
        self->common.contactSlot = RaceContextSlot_AllocItem(
            GetRaceContextPtr(), 0xE, self, self->common.ownerSlot, self->common.driver);
        break;
    default:
        self->common.contactSlot = RaceContextSlot_AllocItem(
            GetRaceContextPtr(), 0xD, self, self->common.ownerSlot, self->common.driver);
        break;
    }
    slot = self->common.contactSlot;
    if (slot != -1) {
        phase = 0;
        RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->phase = phase;
    }
    self->common.contactState = 1;
}

#pragma exceptions reset
