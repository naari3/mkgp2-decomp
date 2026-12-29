/* The item setters and getters other units call (launch, direction,
 * position, owner, homing target, work bytes; each does nothing for a null
 * item), and the item's slot in the race context: taken, opened or locked
 * on a target, freed, and asked for its target kart. */
#include "game/types/ItemObject.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/RaceContextSlot.h"

#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectAccess.h"

/* Sets the item's launch request (ITEM_LAUNCH_*), which its tick acts on. */
void ItemObject_SetLaunch(ItemObject *item, int value) {
    if (item == 0) {
        return;
    }
    item->common.launch = value;
}

void ItemObject_SetDirection(ItemObject *item, Vec direction) {
    if (item != 0) {
        Vec3_Copy(&item->common.dir, &direction);
    }
}

void ItemObject_WritePositionTo(ItemObject *item, Vec position) {
    if (item != 0) {
        Vec3_Copy(&item->position, &position);
    }
}

float *ItemObject_GetPositionPtr(ItemObject *item) {
    if (item != 0) {
        return &item->position.x;
    }
    return 0;
}

void ItemObject_SetOwner(ItemObject *item, int ownerSlot, KartDriver *owner) {
    if (item != 0) {
        item->common.ownerSlot = ownerSlot;
        item->common.driver = owner;
    }
}

void ItemObject_SetHomingTarget(ItemObject *item, KartDriver *target) {
    if (item != 0) {
        item->common.homing = target;
    }
}

void ItemObject_SetWorkByte(ItemObject *item, int index, unsigned char value) {
    if (item == 0) {
        return;
    }
    if (index < 0 || index > 3) {
        return;
    }
    item->work[index] = value;
}

unsigned char ItemObject_GetWorkByte(ItemObject *item, int index) {
    if (item == 0) {
        return 0;
    }
    if (index < 0 || index > 3) {
        return 0;
    }
    return item->work[index];
}

/* Takes a race slot for the item (RACESLOT_ID_TERESA for the Boo,
 * RACESLOT_ID_TRACKER for the rest), with phase NONE, so that it is given a
 * target kart. */
void ItemTracker_AcquireLock(ItemObject *self) {
    if (self == 0) {
        return;
    }
    switch (self->kind) {
    case ITEM_TERESA:
        self->common.contactSlot =
            GetRaceContextPtr()->AllocItem(RACESLOT_ID_TERESA, self, self->common.ownerSlot, self->common.driver);
        break;
    default:
        self->common.contactSlot =
            GetRaceContextPtr()->AllocItem(RACESLOT_ID_TRACKER, self, self->common.ownerSlot, self->common.driver);
        break;
    }
    int slot = self->common.contactSlot;
    if (slot != -1) {
        int phase = RACESLOT_PHASE_NONE;
        GetRaceContextPtr()->GetIfAlive(slot)->phase = phase;
    }
    self->common.contactState = ITEMTRACK_OPEN;
}

/* Frees the item's race slot, if it has one. */
void ItemTracker_ReleaseLock(ItemObject *self) {
    if (self == 0) {
        return;
    }
    if (self->common.contactState == ITEMTRACK_OFF) {
        return;
    }
    int slot = self->common.contactSlot;
    if (slot != -1) {
        GetRaceContextPtr()->Free(slot);
    }
    self->common.contactSlot = -1;
    self->common.contactState = ITEMTRACK_OFF;
}

/* enable != 0: the slot is open for a target again (phase NONE) and the
 * item's hitCooldown restarts at 300; 0: the slot is RACESLOT_PHASE_LOCKED
 * on its current target. */
void ItemTracker_SetTrackPhase(ItemObject *self, int enable) {
    int phase;

    if (self == 0) {
        return;
    }
    if (self->common.contactState == ITEMTRACK_OFF) {
        return;
    }
    int slot = self->common.contactSlot;
    if (slot == -1) {
        return;
    }
    if (enable != 0) {
        phase = RACESLOT_PHASE_NONE;
        GetRaceContextPtr()->GetIfAlive(slot)->phase = phase;
    } else {
        phase = RACESLOT_PHASE_LOCKED;
        GetRaceContextPtr()->GetIfAlive(slot)->phase = phase;
    }
    if (enable != 0) {
        self->common.contactState = ITEMTRACK_OPEN;
    } else {
        self->common.contactState = ITEMTRACK_LOCKED;
    }
    if (enable != 0) {
        self->common.hitCooldown = 300;
    }
}

/* The kart the item's race slot targets, or 0 without a slot. */
KartDriver *ItemTracker_GetTargetKart(ItemObject *self) {
    if (self == 0) {
        return 0;
    }
    if (self->common.contactState == ITEMTRACK_OFF) {
        return 0;
    }
    int slot = self->common.contactSlot;
    if (slot == -1) {
        return 0;
    }
    return GetRaceContextPtr()->GetIfAlive(slot)->targetKart;
}
