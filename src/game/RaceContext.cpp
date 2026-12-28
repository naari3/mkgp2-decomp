/* RaceContext, 0x800A4578..0x800A51F8: the race's slot array
 * (RaceContextSlot, types/RaceContextSlot.h): one slot per race kart, ghost or
 * CPU kart and per live item, which items use to find and lock onto a kart. */
#include "game/types/RaceContextArray.h"
#include "game/RaceContext.h"
#include "game/GameIds.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/Vec.h"
#include "game/MathInline.h"
#include "game/types/ItemObject.h"
#include "game/types/MtxTypes.h"
#include "game/clGame.h"
#include "game/ItemAlias.h"
#include "game/types/mtx_fns.h"
#include "game/ItemObjectAccess.h"
#include "game/types/operator_new.h"
#include "game/PathCursor.h"
#include "game/types/math_fns.h"
#include "game/types/Vec3c.h"
extern "C" {
extern int ItemObject_TryAcquireTarget(RaceContextSlot *self, float range, float halfAngle,
                                       int selfIndex, int otherIndex, RaceContextSlot *other);

} /* extern "C" */

/* ---- RaceContextSlot ---- */

RaceContextSlot::RaceContextSlot()
{
    type = RACESLOT_FREE;
    id = -1;
    phase = RACESLOT_PHASE_NONE;
    modeTimer = 0;
    driver = 0;
    driverIndex = 0;
    word88 = 0;
    word8C = 0;
    target = -1;
    lockedBy = -1;
}

RaceContextSlot::~RaceContextSlot() {}

/* ---- the slot array ---- */

/* ItemObject_TryAcquireTarget (0x800A4F64): homing lock-on test. The target
 * must be free, within maxDist and inside +-halfAngle degrees of the item's
 * heading. Karts (RACESLOT_KART_*) that designate this seeker take priority.
 * Other candidates compete on distance. */
int ItemObject_TryAcquireTarget(RaceContextSlot *self, float maxDist, float halfAngle, int selfIndex,
                                int targetIndex, RaceContextSlot *target) {
    Vec d;
    Vec local;
    float dist;
    float angle;

    d.x = target->pos.x - self->pos.x;
    d.y = target->pos.y - self->pos.y;
    d.z = target->pos.z - self->pos.z;
    dist = Car_Vec3Length(&d);
    PSMTXMultVec(self->mtx, &d, &local);
    angle = 180.0f * atan2f(local.z, local.x) / 3.1415f;
    if (angle < (-90.0f)) {
        angle *= -1.0f;
    } else {
        angle -= 90.0f;
    }

    if (target->phase != RACESLOT_PHASE_NONE) {
        return 0;
    }
    if (maxDist < dist) {
        return 0;
    }
    if (angle < -halfAngle || halfAngle < angle) {
        return 0;
    }
    if (target->type >= RACESLOT_KART_FIRST && target->type <= RACESLOT_KART_LAST &&
        target->lockedBy == selfIndex) {
        self->target = targetIndex;
        self->targetDist = 0.0f;
        target->lockCount++;
    } else {
        if (self->targetDist < dist) {
            return 0;
        }
        self->target = targetIndex;
        self->targetDist = dist;
        target->lockCount++;
    }
    self->targetSlot = target;
    self->targetKart = target->ownerKart;
    return 1;
}

int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target, Vec *out,
                                        float scale) {
    const float(*matrix)[4] = *slot->srcMtx;
    Vec dir;

    dir.x = matrix[0][2];
    dir.y = matrix[1][2];
    dir.z = matrix[2][2];
    PSVECNormalize(&dir, &dir);
    out->x = dir.x * scale;
    out->y = dir.y * scale;
    out->z = dir.z * scale;
    return 1;
}

/* The constructor resets every slot with RaceContextArray::ClearSlots, which the
 * compiler inlines. */
RaceContextArray::RaceContextArray() {
    ClearSlots();
}

/* The RACE_CONTEXT_SLOTS slots are one object, g_raceContexts (clGame.cpp). */
RaceContextArray::~RaceContextArray() {}

/* ---- kart slots ---- */

static inline void Slot_Clear(RaceContextSlot *slot) {
    slot->type = RACESLOT_FREE;
    slot->id = -1;
    slot->phase = RACESLOT_PHASE_NONE;
    slot->modeTimer = 0;
    slot->srcMtx = 0;
    slot->driverIndex = 0;
    slot->word88 = 0;
    slot->word8C = 0;
    slot->target = -1;
    slot->lockedBy = -1;
}

void RaceContextArray::ClearSlots() {
    int index;
    for (index = 0; index < RACE_CONTEXT_SLOTS; index++) {
        Slot_Clear(&this->slots[index]);
    }
}

static inline unsigned char Slot_IsAlive(RaceContextSlot *slot) {
    return slot->type != RACESLOT_FREE;
}

static inline void Slot_InitDriver(RaceContextSlot *slots, int index, int type, int id, float (*srcMtx)[3][4],
                                   KartDriver *ownerKart, int driverIndex) {
    RaceContextSlot *slot = &slots[index];
    if (Slot_IsAlive(slot) != 1) {
        slot->type = type;
        slot->id = id;
        slot->srcMtx = srcMtx;
        slot->srcPos = 0;
        slot->item = 0;
        slot->driverIndex = driverIndex;
        slot->ownerIndex = -1;
        slot->ownerLock = 0x30;
        slot->scale = 1.0f;
        slot->targetSlot = 0;
        slot->ownerKart = ownerKart;
        slot->targetKart = 0;
    }
}

int RaceContextArray::AllocDriver(int type, int id, float (*srcMtx)[3][4], KartDriver *ownerKart,
                                  int driverIndex) {
    int index;
    for (index = 0; index < RACE_CONTEXT_SLOTS; index++) {
        if (this->slots[index].type == RACESLOT_FREE) {
            Slot_InitDriver(this->slots, index, type, id, srcMtx, ownerKart, driverIndex);
            return index;
        }
    }
    return -1;
}

/* ---- item slots, the per-frame pass ---- */

static inline void Slot_InitItem(RaceContextSlot *slots, int index, int id, ItemObject *item,
                                 int ownerIndex, KartDriver *ownerKart) {
    Vec *position = (Vec *)ItemObject_GetPositionPtr(item);
    RaceContextSlot *slot = &slots[index];
    /* The external getter can invalidate the free-slot observation. */
    if (Slot_IsAlive(slot) != 1) {
        slot->type = RACESLOT_ITEM;
        slot->id = id;
        slot->srcMtx = 0;
        slot->srcPos = position;
        slot->item = item;
        slot->driverIndex = -1;
        slot->ownerIndex = ownerIndex;
        slot->ownerLock = 0x30;
        slot->scale = 1.0f;
        slot->targetSlot = 0;
        slot->ownerKart = ownerKart;
        slot->targetKart = 0;
    }
}

int RaceContextArray::AllocItem(int id, ItemObject *item, int ownerIndex,
                                KartDriver *ownerKart) {
    int index;
    for (index = 0; index < RACE_CONTEXT_SLOTS; index++) {
        if (this->slots[index].type == RACESLOT_FREE) {
            Slot_InitItem(this->slots, index, id, item, ownerIndex, ownerKart);
            return index;
        }
    }
    return -1;
}

int RaceContextArray::Free(int index) {
    RaceContextSlot *slot;
    if (index < 0 || index >= RACE_CONTEXT_SLOTS) {
        return index;
    }
    slot = &this->slots[index];
    if (Slot_IsAlive(slot) == 1) {
        Slot_Clear(slot);
    }
    return -1;
}

static inline float Vec_Distance(Vec *a, Vec *b) {
    float dy = b->y - a->y;
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static inline void Slot_TryLock(RaceContextSlot *self, int index, RaceContextSlot *other, float radius) {
    if (self->phase != RACESLOT_PHASE_LOCKED) {
        radius *= self->scale;
        if (!(radius < Vec_Distance(&self->pos, &other->pos))) {
            self->target = index;
            self->targetSlot = other;
            self->targetKart = other->ownerKart;
            self->phase = RACESLOT_PHASE_LOCKED;
            if (self->id == RACESLOT_ID_TRACKER) {
                other->modeTimer = 480;
                other->phase = RACESLOT_PHASE_CAUGHT;
            }
            if (self->id == RACESLOT_ID_TERESA) {
                other->modeTimer = 0;
                other->phase = RACESLOT_PHASE_CAUGHT_BY_TERESA;
            }
        }
    }
}

/* Per-frame pass over the slots. The first loop refreshes every live slot's
 * matrices and position from its source (a matrix or a position vector)
 * and clears its target. Once the race has started, the second loop pairs
 * every live slot with every other one: player karts (RACESLOT_KART_FIRST..
 * LAST) and CPU karts (RACESLOT_CPU_KART) try to acquire each other as
 * targets; an item (RACESLOT_ITEM) counts down ownerLock, which keeps it off
 * its own owner (not for hammers), and locks onto a player kart within 18
 * units or a CPU kart within 24. Then each slot's modeTimer runs down to
 * RACESLOT_PHASE_NONE. */
void RaceContextArray::PerFrameUpdate() {
    int k;
    int i;
    int j;
    int type;
    int otherType;
    RaceContextSlot *slot;
    RaceContextSlot *other;

    for (k = 0; k < RACE_CONTEXT_SLOTS - 1; k++) {
        slot = &this->slots[k];
        if (Slot_IsAlive(slot) == 1) {
            if (slot->srcMtx != 0) {
                PSMTXCopy(*slot->srcMtx, slot->srcCopy);
                slot->srcCopy[0][3] = 0.0f;
                slot->srcCopy[1][3] = 0.0f;
                slot->srcCopy[2][3] = 0.0f;
                PSMTXTranspose(slot->srcCopy, slot->mtx);
                slot->pos.x = (*slot->srcMtx)[0][3];
                slot->pos.y = (*slot->srcMtx)[1][3];
                slot->pos.z = (*slot->srcMtx)[2][3];
            }
            if (slot->srcPos != 0) {
                PSMTXIdentity(slot->mtx);
                PSMTXIdentity(slot->srcCopy);
                slot->pos.x = slot->srcPos->x;
                slot->pos.y = slot->srcPos->y;
                slot->pos.z = slot->srcPos->z;
            }
            slot->targetDist = 10000.0f;
            slot->target = -1;
            slot->lockCount = 0;
        }
    }

    if (!IsRaceStarted()) {
        return;
    }

    for (i = 0; i < RACE_CONTEXT_SLOTS - 1; i++) {
        slot = &this->slots[i];
        if (Slot_IsAlive(slot) == 1) {
            for (j = 0; j < RACE_CONTEXT_SLOTS; j++) {
                other = &this->slots[j];
                if (i == j || Slot_IsAlive(other) != 1) {
                    continue;
                }
                otherType = other->type;
                type = slot->type;
                if (type >= RACESLOT_KART_FIRST && type <= RACESLOT_KART_LAST &&
                    otherType == RACESLOT_CPU_KART) {
                    ItemObject_TryAcquireTarget(slot, 300.0f, 20.0f, i, j, other);
                }
                if (otherType >= RACESLOT_KART_FIRST && otherType <= RACESLOT_KART_LAST &&
                    type == RACESLOT_CPU_KART) {
                    ItemObject_TryAcquireTarget(slot, 260.0f, 24.0f, i, j, other);
                }
                if (type != RACESLOT_ITEM) {
                    continue;
                }
                if (j == slot->ownerIndex) {
                    if (slot->item != 0 && ItemClass_GetCategory(slot->item->kind) == ITEMCAT_HAMMER) {
                        continue;
                    }
                    slot->ownerLock--;
                    if (slot->ownerLock <= 0) {
                        slot->ownerIndex = -1;
                    }
                    continue;
                }
                if (otherType >= RACESLOT_KART_FIRST && otherType <= RACESLOT_KART_LAST) {
                    Slot_TryLock(slot, j, other, 18.0f);
                }
                if (otherType == RACESLOT_CPU_KART) {
                    Slot_TryLock(slot, j, other, 24.0f);
                }
            }
            if (slot->modeTimer > 0) {
                slot->modeTimer--;
                if (slot->modeTimer <= 0) {
                    slot->phase = RACESLOT_PHASE_NONE;
                }
            }
        }
    }
}

RaceContextSlot *RaceContextArray::GetIfAlive(int index) {
    RaceContextSlot *slot;
    if (index < 0 || index >= RACE_CONTEXT_SLOTS) {
        return 0;
    }
    slot = &this->slots[index];
    if (Slot_IsAlive(slot) & 1) {
        return slot;
    }
    return 0;
}
