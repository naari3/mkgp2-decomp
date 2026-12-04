/* ---- RaceContextSlotGet.c ---- */
/* Observed slot view; the complete runtime class is not yet established. */
#include "game/types/RaceContextSlot.h"

static inline unsigned char Slot_IsAlive(RaceContextSlot* slot)
{
    return slot->type != -1;
}

RaceContextSlot* RaceContextSlot_GetIfAlive(RaceContextSlot* slots, int index)
{
    RaceContextSlot* slot;
    if (index < 0 || index >= 128) {
        return 0;
    }
    slot = &slots[index];
    if (Slot_IsAlive(slot) & 1) {
        return slot;
    }
    return 0;
}

/* ---- RaceContext.c ---- */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
/* ---- ItemObjectManager_PerFrameUpdate.c ---- */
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

/* ---- RaceContextSlot.c ---- */
#include "game/types/RaceContextSlot.h"

extern float* ItemObject_GetPositionPtr(struct ItemObject* item);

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
        slot->scale = 1.0f;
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

/* ---- RaceContextSlotDriver.c ---- */
#include "game/types/RaceContextSlot.h"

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
        slot->scale = 1.0f;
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

#pragma cplusplus on

/* ---- RaceContextArray.cpp ---- */
/* Observed 0xBC-byte slot view; unknown fields remain padding. */
#include "game/types/RaceContextSlot.h"

extern "C" {
void *RaceContextSlot_Dtor(void*, short);
void RaceContextSlot_Init(void*);
void __destroy_arr(void*, void (*)(void*, short), unsigned long, unsigned long);
void __construct_array(void*, void (*)(void*), void (*)(void*, short), unsigned long, unsigned long);
void MemoryManager_TimedFree(void*);

RaceContextSlot* RaceContextArray_Dtor(RaceContextSlot* self, short freeFlag)
{
    if (self) {
        __destroy_arr(self, (void (*)(void*, short))RaceContextSlot_Dtor, sizeof(RaceContextSlot), 128);
        if (freeFlag > 0) MemoryManager_TimedFree(self);
    }
    return self;
}
}

/* ---- RaceContextArrayInit.cpp ---- */
/* Observed 0xBC-byte slot view; unknown fields remain padding. */
#include "game/types/RaceContextSlot.h"

extern "C" {
void *RaceContextSlot_Dtor(void*, short);
void RaceContextSlot_Init(void*);
void __construct_array(void*, void (*)(void*), void (*)(void*, short), unsigned long, unsigned long);
}

/* Whole-array reset like RankingTable_Init; the by-reference clear keeps the
 * -1/0 constants inside the 8x-unrolled loop. */
static inline void ClearSlot(RaceContextSlot& s)
{
    s.type = -1; s.id = -1; s.word08 = 0; s.word0C = 0; s.driver = 0;
    s.index84 = 0; s.word88 = 0; s.word8C = 0; s.index90 = -1; s.index94 = -1;
}
static inline void InitializeSlots(RaceContextSlot* self)
{
    for (int index = 0; index < 128; index++) {
        ClearSlot(self[index]);
    }
}

extern "C" RaceContextSlot* RaceContextArray_Init(RaceContextSlot* self)
{
    __construct_array(self, RaceContextSlot_Init, (void (*)(void*, short))RaceContextSlot_Dtor, sizeof(RaceContextSlot), 128);
    InitializeSlots(self);
    return self;
}

#pragma cplusplus reset

/* ---- ISE_ScaleColumnDirectionByMagnitude.c ---- */
#include "game/types/RaceContextSlot.h"

extern void Vec3_Normalize(const Vec *src, Vec *dst);

int ISE_ScaleColumnDirectionByMagnitude(RaceContextSlot *slot, RaceContextSlot *target,
                                       Vec *out, float scale)
{
    const float (*matrix)[4] = *slot->srcMtx;
    Vec dir;

    dir.x = matrix[0][2];
    dir.y = matrix[1][2];
    dir.z = matrix[2][2];
    Vec3_Normalize(&dir, &dir);
    out->x = dir.x * scale;
    out->y = dir.y * scale;
    out->z = dir.z * scale;
    return 1;
}

/* ---- ItemObject_TryAcquireTarget.c ---- */
/* ItemObject_TryAcquireTarget (0x800A4F64): homing lock-on test. The target
 * must be free, within maxDist and inside +-halfAngle degrees of the item's
 * heading. Karts of types 0..3 that designate this seeker take priority.
 * Other candidates compete on distance. */
#include "game/MathInline.h"
#include "game/types/RaceContextSlot.h"

extern void PSMTXMultVec(float mtx[3][4], const Vec3f *in, Vec3f *out);
extern double atan2(double y, double x);

int ItemObject_TryAcquireTarget(RaceContextSlot *self, float maxDist, float halfAngle,
                                int selfIndex, int targetIndex, RaceContextSlot *target)
{
    Vec3f d;
    Vec3f local;
    float dist;
    float angle;

    d.x = target->pos.x - self->pos.x;
    d.y = target->pos.y - self->pos.y;
    d.z = target->pos.z - self->pos.z;
    dist = MathInline_sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    PSMTXMultVec(self->mtx, &d, &local);
    angle = 180.0f * (float)atan2(local.z, local.x) / 3.1415f;
    if (angle < (-90.0f)) {
        angle *= (-1.0f);
    } else {
        angle -= 90.0f;
    }

    if (target->phase != 0) {
        return 0;
    }
    if (maxDist < dist) {
        return 0;
    }
    if (angle < -halfAngle || halfAngle < angle) {
        return 0;
    }
    if (target->type >= 0 && target->type <= 3 && target->index94 == selfIndex) {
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
#pragma pop

/* ---- RaceContextSlot_Dtor.c ---- */
#pragma push
#pragma exceptions on
extern void MemoryManager_TimedFree(void *);

void *RaceContextSlot_Dtor(void *self, short flag)
{
    if (self != 0 && flag > 0) {
        MemoryManager_TimedFree(self);
    }
    return self;
}
#pragma pop
