#include "game/ItemEffectState.h"
#include "game/types/ItemClassRow.h"
#include "game/KartMovement.h"
#include "game/KartItem.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/pmf.h"

/* RearTargetPicker, .text 0x8007ADC0..0x8007B798: picks the kart an item
 * thrown backwards goes for. One of three range tests is chosen by the item
 * type and kept as a pointer to member function; every frame the test runs
 * over the eight kart slots and the nearest hit becomes the current target.
 *
 * The three `&RearTargetPicker::FindRearTarget_vN` constants of
 * the RearTargetPicker constructor are the 12-byte records at .data 0x803FE078
 * (the compiler writes them in the order the function names them). */

extern "C" {
#include "game/PathCursor.h"
#include "game/clGame.h"
}

#include "game/types/RearTarget.h"

#include "game/types/RearTargetPicker.h"

static inline unsigned char HasRearTargetFlag(ItemEffectBus *flags, unsigned long long mask) {
    if ((flags->mask & mask) == 0) {
        return 0;
    }
    return 1;
}

int RearTargetPicker::FindRangedTarget(KartDriver *target, RearTarget *result) {
    Vec right, forward, delta;
    float(*matrix)[4];
    float dot;
    if (!target) {
        return 0;
    }
    if (target == kart) {
        return 0;
    }
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) {
        return 0;
    }
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) {
        return 0;
    }
    result->kart = target;
    matrix = kart->GetKartRootMtx();
    target->GetJointPosition(-1, &delta);
    delta.x -= matrix[0][3];
    delta.y = 0.0f;
    delta.z -= matrix[2][3];
    result->distance = PSVECMag(&delta);
    if (result->distance > 820.0f) {
        return 0;
    }
    right.x = matrix[0][0];
    right.y = 0.0f;
    right.z = matrix[2][0];
    forward.x = matrix[0][2];
    forward.y = 0.0f;
    forward.z = matrix[2][2];
    PSVECNormalize(&delta, &delta);
    PSVECNormalize(&right, &right);
    PSVECNormalize(&forward, &forward);
    dot = PSVECDotProduct(&right, &delta);
    if (PSVECDotProduct(&forward, &delta) < 0.0f) {
        return 0;
    }
    if ((float)__fabs(dot) < 0.6f) {
        result->side = 0;
    } else if (dot < 0.0f) {
        target->SetAnimWallHitA();
    } else {
        target->SetAnimWallHitB();
    }
    return 1;
}

int RearTargetPicker::FindTongueTarget(KartDriver *target, RearTarget *result) {
    Vec right, forward, delta;
    float(*matrix)[4];
    float dot;
    if (!target) {
        return 0;
    }
    if (target == kart) {
        return 0;
    }
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) {
        return 0;
    }
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) {
        return 0;
    }
    result->kart = target;
    matrix = kart->GetKartRootMtx();
    target->GetJointPosition(-1, &delta);
    if ((float)__fabs(delta.y - matrix[1][3]) > 40.0f) {
        return 0;
    }
    delta.x -= matrix[0][3];
    delta.y = 0.0f;
    delta.z -= matrix[2][3];
    result->distance = PSVECMag(&delta);
    if (result->distance > 80.0f) {
        return 0;
    }
    right.x = matrix[0][0];
    right.y = 0.0f;
    right.z = matrix[2][0];
    forward.x = matrix[0][2];
    forward.y = 0.0f;
    forward.z = matrix[2][2];
    PSVECNormalize(&delta, &delta);
    PSVECNormalize(&right, &right);
    PSVECNormalize(&forward, &forward);
    dot = PSVECDotProduct(&right, &delta);
    if (PSVECDotProduct(&forward, &delta) < 0.0f && (float)__fabs(dot) < 0.5f) {
        return 1;
    }
    if ((float)__fabs(dot) < 0.6f) {
        result->side = 0;
    } else if (dot < 0.0f) {
        result->side = 2;
    } else {
        result->side = 1;
    }
    return 1;
}

int RearTargetPicker::FindMeleeTarget(KartDriver *target, RearTarget *result) {
    Vec right, forward, delta;
    float(*matrix)[4];
    float dot;
    if (!target) {
        return 0;
    }
    if (target == kart) {
        return 0;
    }
    unsigned char hidden = HasRearTargetFlag(target->itemBus, 0x80ULL);
    if (hidden) {
        return 0;
    }
    if ((target->itemBus->mask & 0x8000000000ULL) != 0) {
        return 0;
    }
    result->kart = target;
    matrix = kart->GetKartRootMtx();
    target->GetJointPosition(-1, &delta);
    if ((float)__fabs(delta.y - matrix[1][3]) > 40.0f) {
        return 0;
    }
    delta.x -= matrix[0][3];
    delta.y = 0.0f;
    delta.z -= matrix[2][3];
    result->distance = PSVECMag(&delta);
    if (result->distance > 40.0f) {
        return 0;
    }
    right.x = matrix[0][0];
    right.y = 0.0f;
    right.z = matrix[2][0];
    forward.x = matrix[0][2];
    forward.y = 0.0f;
    forward.z = matrix[2][2];
    PSVECNormalize(&delta, &delta);
    PSVECNormalize(&right, &right);
    PSVECNormalize(&forward, &forward);
    dot = PSVECDotProduct(&right, &delta);
    if (PSVECDotProduct(&forward, &delta) < 0.0f && (float)__fabs(dot) < 0.5f) {
        return 1;
    }
    if ((float)__fabs(dot) < 0.5f) {
        result->side = 0;
    } else if (dot < 0.0f) {
        result->side = 2;
    } else {
        result->side = 1;
    }
    return 1;
}

/* 0x8007B44C */
extern "C" RearTarget *RearTargetPicker_GetTarget(RearTargetPicker *self)
{
    if (self->cur.kart == 0) {
        return 0;
    }
    return &self->cur;
}

/* 0x8007B468: start over for an item type and choose its range test. */
extern "C" void RearTargetPicker_Init(RearTargetPicker *self, int type)
{
    self->cur.Reset();
    self->type = type;
    self->picked = -1;
    switch (self->type) {
    case ITEMTARGET_MELEE:
        self->find = PMF_OF(&RearTargetPicker::FindMeleeTarget);
        break;
    case ITEMTARGET_TONGUE:
        self->find = PMF_OF(&RearTargetPicker::FindTongueTarget);
        break;
    case ITEMTARGET_RANGED:
        self->find = PMF_OF(&RearTargetPicker::FindRangedTarget);
        break;
    default:
        PMF_CLEAR(self->find);
        break;
    }
}

/* RearTargetPicker_PickNearest @ 0x8007B534: runs the test over every
 * kart slot and picks the nearest hit, keeping the previous pick when it
 * still passes. */
extern "C" int RearTargetPicker_PickNearest(RearTargetPicker *self)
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
            PMF_CALL(self, self->find)(RaceSlot_GetDriverPtr(i), &entries[i]);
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
RearTargetPicker::RearTargetPicker(KartDriver *kart) {
    this->kart = kart;
    type = -1;
    picked = -1;
    PMF_CLEAR(find);
    cur.Reset();
}
