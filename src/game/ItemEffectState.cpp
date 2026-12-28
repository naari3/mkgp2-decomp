#include "game/ItemEffectState.h"
#include "game/types/ItemClassRow.h"
#include "game/KartMovement.h"
#include "game/KartItem.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/pmf.h"
#include "game/types/RearTarget.h"
#include "game/types/RearTargetPicker.h"

/* RearTargetPicker, .text 0x8007ADC0..0x8007B798: picks the kart an item
 * thrown backwards goes for. One of three range tests is chosen by the item
 * type and kept as a pointer to member function; every frame the test runs
 * over the eight kart slots and the nearest hit becomes the current target.
 *
 * The three member pointers the constructor picks from
 * (`&RearTargetPicker::FindRangedTarget`, FindTongueTarget and
 * FindMeleeTarget) are the 12-byte records at .data 0x803FE078 (the
 * compiler writes them in the order the function names them). */

#include "game/PathCursor.h"
#include "game/clGame.h"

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
    unsigned char hidden = HasRearTargetFlag(target->itemBus, ITEMFX_REIKONKA);
    if (hidden) {
        return 0;
    }
    if ((target->itemBus->mask & ITEMFX_INVISIBLE) != 0) {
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
    unsigned char hidden = HasRearTargetFlag(target->itemBus, ITEMFX_REIKONKA);
    if (hidden) {
        return 0;
    }
    if ((target->itemBus->mask & ITEMFX_INVISIBLE) != 0) {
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
    unsigned char hidden = HasRearTargetFlag(target->itemBus, ITEMFX_REIKONKA);
    if (hidden) {
        return 0;
    }
    if ((target->itemBus->mask & ITEMFX_INVISIBLE) != 0) {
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
RearTarget *RearTargetPicker::GetTarget() {
    if (this->cur.kart == 0) {
        return 0;
    }
    return &this->cur;
}

/* 0x8007B468: start over for an item type and choose its range test. */
void RearTargetPicker::Init(int type) {
    this->cur.Reset();
    this->type = type;
    this->picked = -1;
    switch (this->type) {
    case ITEMTARGET_MELEE:
        this->find = PMF_OF(&RearTargetPicker::FindMeleeTarget);
        break;
    case ITEMTARGET_TONGUE:
        this->find = PMF_OF(&RearTargetPicker::FindTongueTarget);
        break;
    case ITEMTARGET_RANGED:
        this->find = PMF_OF(&RearTargetPicker::FindRangedTarget);
        break;
    default:
        PMF_CLEAR(this->find);
        break;
    }
}

/* RearTargetPicker::PickNearest @ 0x8007B534: runs the test over every
 * kart slot and picks the nearest hit, keeping the previous pick when it
 * still passes. */
int RearTargetPicker::PickNearest() {
    RearTarget entries[8];
    int i;
    int best;

    if (this->kart == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        this->ResetEntry(&entries[i]);
        if (PMF_IS_SET(this->find)) {
            PMF_CALL(this, this->find)(RaceSlot_GetDriverPtr(i), &entries[i]);
        }
    }
    best = -1;
    for (i = 0; i < 8; i++) {
        if (entries[i].side >= 0) {
            if (i == this->picked) {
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
        if (this->cur.kart == entries[best].kart) {
            this->cur.repeat++;
        } else {
            this->cur.repeat = 1;
        }
        this->cur.kart = entries[best].kart;
        this->cur.distance = entries[best].distance;
        this->cur.side = entries[best].side;
    } else {
        this->ResetEntry(0);
    }
    this->picked = best;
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
