/* ---- ItemTracker.c ---- */
/* Acquire, phase and release an item's slot in the race contact registry. */
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int index);
extern int RaceContextSlot_Free(RaceContextSlot *slots, int index);
extern int RaceContextSlot_AllocItem(RaceContextSlot *slots, int id, ItemObject *item,
                                    int ownerIndex, KartDriver *ownerKart);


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

/* ---- ItemObject_GetByteAt0xEC.c ---- */
#pragma push
#pragma exceptions off
#include "game/ItemObjectAccess.h"
#include "game/types/ItemObject.h"

unsigned char ItemObject_GetByteAt0xEC(ItemObject *item, int index) {
    if (item == 0) {
        return 0;
    }
    if (index < 0 || index > 3) {
        return 0;
    }
    return item->work[index];
}

void ItemObject_SetByteAt0xEC(ItemObject *item, int index, unsigned char value) {
    if (item == 0) {
        return;
    }
    if (index < 0 || index > 3) {
        return;
    }
    item->work[index] = value;
}

void ItemObject_SetField168(ItemObject *item, KartDriver *target) {
    if (item != 0) {
        item->common.homing = target;
    }
}

void ItemObject_SetPair180(ItemObject *item, int ownerSlot, KartDriver *owner) {
    if (item != 0) {
        item->common.ownerSlot = ownerSlot;
        item->common.driver = owner;
    }
}

float *ItemObject_GetPositionPtr(ItemObject *item) {
    if (item != 0) {
        return &item->position.x;
    }
    return 0;
}
#pragma pop

/* ---- ItemObject_WriteVectors.c ---- */
#include "game/ItemObjectAccess.h"
#include "game/types/ItemObject.h"

extern void Vec3_Copy(Vec *dst, const Vec *src);

void ItemObject_WritePositionTo(ItemObject *item, const Vec *position)
{
    if (item != 0) {
        Vec3_Copy(&item->position, position);
    }
}

void ItemObject_WriteVec3At0x190To(ItemObject *item, const Vec *direction)
{
    if (item != 0) {
        Vec3_Copy(&item->common.dir, direction);
    }
}

/* ---- ItemObject_SetByte18c.c ---- */
#pragma push
#pragma exceptions off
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
#pragma pop
