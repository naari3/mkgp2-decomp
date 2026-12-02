/* ItemObjectManager_PerFrameUpdate (0x800A45B8): per-frame pass over the
 * race-context slot array. The first loop refreshes every live slot's
 * matrices and position from its source (a matrix or a position vector)
 * and clears its target. Once the race has started, the second loop pairs
 * every live slot with every other one: karts (types 0..3) and type-6
 * objects try to acquire each other as targets, and a type-7 slot either
 * counts down its lock on its own target or locks onto a kart/type-6 slot
 * that comes within its hit radius. */
#include "game/MathInline.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

typedef float Mtx[3][4];

extern unsigned char IsRaceStarted(void);
extern signed char ItemClass_GetFlagByte1(int itemId);
extern int ItemObject_TryAcquireTarget(RaceContextSlot *self, float range, float halfAngle,
                                       int selfIndex, int otherIndex, RaceContextSlot *other);
extern void PSMTXIdentity(Mtx *m);
extern void PSMTXCopy(Mtx *src, Mtx *dst);
extern void PSMTXTranspose(Mtx *src, Mtx *dst);

static inline unsigned int Slot_IsAlive(RaceContextSlot *slot)
{
    return slot->type != -1;
}

static inline float Vec_Distance(Vec *a, Vec *b)
{
    float dy = b->y - a->y;
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    return MathInline_sqrtf(dx * dx + dy * dy + dz * dz);
}

static inline void Slot_TryLock(RaceContextSlot *self, int index, RaceContextSlot *other, float radius)
{
    if (self->phase != 3) {
        radius *= self->scale;
        if (!(radius < Vec_Distance(&self->pos, &other->pos))) {
            self->target = index;
            self->targetSlot = other;
            self->targetKart = other->ownerKart;
            self->phase = 3;
            if (self->id == 0xD) {
                other->modeTimer = 480;
                other->phase = 1;
            }
            if (self->id == 0xE) {
                other->modeTimer = 0;
                other->phase = 2;
            }
        }
    }
}

#pragma use_lmw_stmw on

void ItemObjectManager_PerFrameUpdate(RaceContextSlot *slots)
{
    int k;
    int i;
    int j;
    int type;
    int otherType;
    RaceContextSlot *slot;
    RaceContextSlot *other;

    for (k = 0; k < 127; k++) {
        slot = &slots[k];
        if (Slot_IsAlive(slot) == 1) {
            if (slot->srcMtx != 0) {
                PSMTXCopy(slot->srcMtx, &slot->srcCopy);
                slot->srcCopy[0][3] = 0.0f;
                slot->srcCopy[1][3] = 0.0f;
                slot->srcCopy[2][3] = 0.0f;
                PSMTXTranspose(&slot->srcCopy, &slot->mtx);
                slot->pos.x = (*slot->srcMtx)[0][3];
                slot->pos.y = (*slot->srcMtx)[1][3];
                slot->pos.z = (*slot->srcMtx)[2][3];
            }
            if (slot->srcPos != 0) {
                PSMTXIdentity(&slot->mtx);
                PSMTXIdentity(&slot->srcCopy);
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

    for (i = 0; i < 127; i++) {
        slot = &slots[i];
        if (Slot_IsAlive(slot) == 1) {
            for (j = 0; j < 128; j++) {
                other = &slots[j];
                if (i == j || Slot_IsAlive(other) != 1) {
                    continue;
                }
                otherType = other->type;
                type = slot->type;
                if (type >= 0 && type <= 3 && otherType == 6) {
                    ItemObject_TryAcquireTarget(slot, 300.0f, 20.0f, i, j, other);
                }
                if (otherType >= 0 && otherType <= 3 && type == 6) {
                    ItemObject_TryAcquireTarget(slot, 260.0f, 24.0f, i, j, other);
                }
                if (type != 7) {
                    continue;
                }
                if (j == slot->ownerIndex) {
                    if (slot->item != 0 && ItemClass_GetFlagByte1(slot->item->kind) == 1) {
                        continue;
                    }
                    slot->ownerLock--;
                    if (slot->ownerLock <= 0) {
                        slot->ownerIndex = -1;
                    }
                    continue;
                }
                if (otherType >= 0 && otherType <= 3) {
                    Slot_TryLock(slot, j, other, 18.0f);
                }
                if (otherType == 6) {
                    Slot_TryLock(slot, j, other, 24.0f);
                }
            }
            if (slot->modeTimer > 0) {
                slot->modeTimer--;
                if (slot->modeTimer <= 0) {
                    slot->phase = 0;
                }
            }
        }
    }
}

#pragma use_lmw_stmw reset
