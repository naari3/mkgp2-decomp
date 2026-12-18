#include "game/KartMovement.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/pmf.h"

/* RearTargetPicker, .text 0x8007ADC0..0x8007B798: picks the kart an item
 * thrown backwards goes for. One of three range tests is chosen by the item
 * type and kept as a pointer to member function; every frame the test runs
 * over the eight kart slots and the nearest hit becomes the current target.
 *
 * The three `&RearTargetPicker::FindRearTarget_vN` constants of
 * RearTargetPicker_Init are the 12-byte records at .data 0x803FE078
 * (the compiler writes them in the order the function names them). */

extern "C" {
float *KartDriver_GetKartRootMtx(KartDriver *);
void KartDriver_GetJointPosition(KartDriver *, int, Vec3 *);
float Vec3_Magnitude(Vec3 *);
void Vec3_Normalize(Vec3 *, Vec3 *);
float Vec3_Dot(Vec3 *, Vec3 *);
void SetAnimWallHitA(KartDriver *);
void SetAnimWallHitB(KartDriver *);
KartDriver *GetKartSlotKartVariant(int slot);
}

struct RearTarget {
    KartDriver *kart;
    float distance;
    int side;   /* 0 behind, 1 right, 2 left; -1 none */
    int repeat; /* frames the same kart was picked */

    void Reset()
    {
        kart = 0;
        distance = 99999.9f;
        side = -1;
        repeat = 0;
    }
};

struct RearTargetPicker;
PMF_TYPE(RearTargetTest, RearTargetPicker, int, (KartDriver *target, RearTarget *result));

struct RearTargetPicker {
    int type;            /* 0x00: item type the test was chosen for */
    int picked;          /* 0x04: kart slot of the current target, -1 none */
    KartDriver *kart;    /* 0x08: the kart that holds the item */
    RearTargetTest find; /* 0x0C */
    RearTarget cur;      /* 0x18 */

    void ResetEntry(RearTarget *e)
    {
        if (e == 0) {
            e = &cur;
        }
        e->Reset();
    }
    int FindRearTarget_v1(KartDriver *target, RearTarget *result);
    int FindRearTarget_v2(KartDriver *target, RearTarget *result);
    int FindRearTarget_v3(KartDriver *target, RearTarget *result);
};

static inline unsigned char HasRearTargetFlag(ItemEffectBus *flags, unsigned long long mask) {
    if ((flags->mask & mask) == 0) return 0;
    return 1;
}

int RearTargetPicker::FindRearTarget_v1(KartDriver *target, RearTarget *result) {
    Vec3 right, forward, delta;
    float *matrix;
    float dot;
    if (!target) return 0;
    if (target == kart) return 0;
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) return 0;
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) return 0;
    result->kart = target;
    matrix = KartDriver_GetKartRootMtx(kart);
    KartDriver_GetJointPosition(target, -1, &delta);
    delta.x -= matrix[3];
    delta.y = 0.0f;
    delta.z -= matrix[11];
    result->distance = Vec3_Magnitude(&delta);
    if (result->distance > 820.0f) return 0;
    right.x = matrix[0]; right.y = 0.0f; right.z = matrix[8];
    forward.x = matrix[2]; forward.y = 0.0f; forward.z = matrix[10];
    Vec3_Normalize(&delta, &delta);
    Vec3_Normalize(&right, &right);
    Vec3_Normalize(&forward, &forward);
    dot = Vec3_Dot(&right, &delta);
    if (Vec3_Dot(&forward, &delta) < 0.0f) return 0;
    if ((float)__fabs(dot) < 0.6f) result->side = 0;
    else if (dot < 0.0f) SetAnimWallHitA(target);
    else SetAnimWallHitB(target);
    return 1;
}

int RearTargetPicker::FindRearTarget_v2(KartDriver *target, RearTarget *result) {
    Vec3 right, forward, delta;
    float *matrix;
    float dot;
    if (!target) return 0;
    if (target == kart) return 0;
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) return 0;
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) return 0;
    result->kart = target;
    matrix = KartDriver_GetKartRootMtx(kart);
    KartDriver_GetJointPosition(target, -1, &delta);
    if ((float)__fabs(delta.y - matrix[7]) > 40.0f) return 0;
    delta.x -= matrix[3];
    delta.y = 0.0f;
    delta.z -= matrix[11];
    result->distance = Vec3_Magnitude(&delta);
    if (result->distance > 80.0f) return 0;
    right.x = matrix[0]; right.y = 0.0f; right.z = matrix[8];
    forward.x = matrix[2]; forward.y = 0.0f; forward.z = matrix[10];
    Vec3_Normalize(&delta, &delta);
    Vec3_Normalize(&right, &right);
    Vec3_Normalize(&forward, &forward);
    dot = Vec3_Dot(&right, &delta);
    if (Vec3_Dot(&forward, &delta) < 0.0f && (float)__fabs(dot) < 0.5f) return 1;
    if ((float)__fabs(dot) < 0.6f) result->side = 0;
    else if (dot < 0.0f) result->side = 2;
    else result->side = 1;
    return 1;
}

int RearTargetPicker::FindRearTarget_v3(KartDriver *target, RearTarget *result) {
    Vec3 right, forward, delta;
    float *matrix;
    float dot;
    if (!target) return 0;
    if (target == kart) return 0;
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) return 0;
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) return 0;
    result->kart = target;
    matrix = KartDriver_GetKartRootMtx(kart);
    KartDriver_GetJointPosition(target, -1, &delta);
    if ((float)__fabs(delta.y - matrix[7]) > 40.0f) return 0;
    delta.x -= matrix[3];
    delta.y = 0.0f;
    delta.z -= matrix[11];
    result->distance = Vec3_Magnitude(&delta);
    if (result->distance > 40.0f) return 0;
    right.x = matrix[0]; right.y = 0.0f; right.z = matrix[8];
    forward.x = matrix[2]; forward.y = 0.0f; forward.z = matrix[10];
    Vec3_Normalize(&delta, &delta);
    Vec3_Normalize(&right, &right);
    Vec3_Normalize(&forward, &forward);
    dot = Vec3_Dot(&right, &delta);
    if (Vec3_Dot(&forward, &delta) < 0.0f && (float)__fabs(dot) < 0.5f) return 1;
    if ((float)__fabs(dot) < 0.5f) result->side = 0;
    else if (dot < 0.0f) result->side = 2;
    else result->side = 1;
    return 1;
}


/* 0x8007B44C */
extern "C" RearTarget *ItemEffectMgr_GetPickedSlot(RearTargetPicker *self)
{
    if (self->cur.kart == 0) {
        return 0;
    }
    return &self->cur;
}

/* 0x8007B468: start over for an item type and choose its range test. */
extern "C" void ItemEffectState_Init(RearTargetPicker *self, int type)
{
    self->cur.Reset();
    self->type = type;
    self->picked = -1;
    switch (self->type) {
    case 1:
        self->find = PMF_OF(&RearTargetPicker::FindRearTarget_v3);
        break;
    case 9:
        self->find = PMF_OF(&RearTargetPicker::FindRearTarget_v2);
        break;
    case 6:
        self->find = PMF_OF(&RearTargetPicker::FindRearTarget_v1);
        break;
    default:
        self->find = 0;
        break;
    }
}

/* ItemEffectMgr_TickPickLowestTimer @ 0x8007B534: runs the test over every
 * kart slot and picks the nearest hit, keeping the previous pick when it
 * still passes. */
extern "C" int ItemEffectMgr_TickPickLowestTimer(RearTargetPicker *self)
{
    RearTarget entries[8];
    int i;
    int best;

    if (self->kart == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        self->ResetEntry(&entries[i]);
        if (PMF_IS_SET(self->find)) {
            PMF_CALL(self, self->find)(GetKartSlotKartVariant(i), &entries[i]);
        }
    }
    best = -1;
    for (i = 0; i < 8; i++) {
        if (entries[i].side >= 0) {
            if (i == self->picked) {
                best = i;
                break;
            }
            if (best == -1) {
                best = i;
            } else if (entries[i].distance < entries[best].distance) {
                best = i;
            }
        }
    }
    if (best != -1) {
        if (self->cur.kart == entries[best].kart) {
            self->cur.repeat++;
        } else {
            self->cur.repeat = 1;
        }
        self->cur.kart = entries[best].kart;
        self->cur.distance = entries[best].distance;
        self->cur.side = entries[best].side;
    } else {
        self->ResetEntry(0);
    }
    self->picked = best;
    return 1;
}

/* 0x8007B74C: the constructor. */
extern "C" void ItemEffectState_DefaultInit(RearTargetPicker *self, KartDriver *kart)
{
    self->kart = kart;
    self->type = -1;
    self->picked = -1;
    self->find = 0;
    self->cur.Reset();
}
