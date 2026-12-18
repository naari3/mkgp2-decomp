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
    float unk0C;            /* 0x0C */
    float unk10;            /* 0x10 */
    float unk14;            /* 0x14 */
} KartSpeedCurve;

/* The movement parameters of one kart: by character, cc class and kart
 * (normal/gold, original, original enhanced), see GetKartParamBlock. Only
 * the members the setup code names are named. */
typedef struct KartParamSet {
    float unk00[10];                    /* 0x00 */
    float gripLimit;                    /* 0x28 */
    float unk2C[5];                     /* 0x2C */
    float responseScale;                /* 0x40 */
    float unk44[6];                     /* 0x44 */
    int unk5C;                          /* 0x5C: always 1 */
    float unk60[12];                    /* 0x60 */
    Vec3f box[8];                       /* 0x90: (+-6, 0, +-8) twice */
    const KartSpeedCurve *speedCurves;  /* 0xF0 */
    int numSpeedCurves;                 /* 0xF4: always 7 */
} KartParamSet;

#endif
