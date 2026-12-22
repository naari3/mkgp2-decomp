#ifndef GAME_TYPES_KARTPARAMSET_H
#define GAME_TYPES_KARTPARAMSET_H

#include "game/types/Vec3f.h"

/* One speed curve of a kart parameter set: seven (x, y) points and the
 * values that go with them. Read by the kart movement setup through
 * KartParamSet.speedCurves (MovementSettings.speedTable). */
typedef struct KartSpeedCurve {
    const float *points;    /* 0x00: numPoints (x, y) pairs */
    int numPoints;          /* 0x04: always 7 */
    float maxX;             /* 0x08: always 5000 */
    float unused0C;            /* 0x0C */
    float unused10;            /* 0x10 */
    float unused14;            /* 0x14 */
} KartSpeedCurve;

/* The movement parameters of one kart: by character, cc class and kart
 * (normal/gold, original, original enhanced), see GetKartParamBlock. The
 * names come from what KartMovement.cpp's physics step does with them; the
 * unk members are read nowhere in the game. */
typedef struct KartParamSet {
    float unused00;                        /* 0x00 */
    float gripDamping;                  /* 0x04: damping target while the tyres hold */
    float slideDamping;                 /* 0x08: damping target while the kart slides */
    float unused0C[3];                     /* 0x0C */
    float drag;                         /* 0x18: share of the last velocity that pushes back */
    float unused1C[3];                     /* 0x1C */
    float gripLimit;                    /* 0x28: force the tyres take before the kart slides */
    float minResponse;                  /* 0x2C: lowest response while sliding (times mueScale) */
    float responseRise;                 /* 0x30: step of the response towards its target */
    float responseFall;                 /* 0x34 */
    float dampingStep;                  /* 0x38: step of the damping towards its target */
    float unused3C;                        /* 0x3C */
    float responseScale;                /* 0x40 */
    float unused44[3];                     /* 0x44 */
    float keepAhead;                    /* 0x50: velocity kept per step when it points ahead */
    float keepSideways;                 /* 0x54: ... when it points sideways */
    float unused58;                        /* 0x58 */
    int unused5C;                          /* 0x5C: always 1 */
    float carryOver;                    /* 0x60: share of the velocity carried to the next step */
    float yawThreshold;                 /* 0x64: drift angle from which the yaw is corrected */
    float yawStraightGain;              /* 0x68: correction while steering straight */
    float yawLimit;                     /* 0x6C: the drift angle is clamped to +-this */
    float yawBoostBasis;                /* 0x70: correction while boosting */
    float yawBoostGain;                 /* 0x74 */
    float yawOffset;                    /* 0x78: correction while steering, offset ... */
    float yawGain;                      /* 0x7C: ... and gain on the turn amount */
    float alignResponse;                /* 0x80: response added while moving where the kart points */
    float boostExtraSpeed;              /* 0x84: speed added on top of a boost */
    float wheelRadius;                  /* 0x88: wheel spin from the speed */
    float driveWheelRadius;             /* 0x8C: drive wheel spin from the drive speed */
    Vec3f box[8];                       /* 0x90: (+-6, 0, +-8) twice */
    const KartSpeedCurve *speedCurves;  /* 0xF0 */
    int numSpeedCurves;                 /* 0xF4: always 7 */
} KartParamSet;

#endif
