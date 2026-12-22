#ifndef GAME_TYPES_COURSEDATA_H
#define GAME_TYPES_COURSEDATA_H

#include "game/types/Vec3f.h"

/* One row of the per-course table g_courseParamTable[cup][longRound]
 * (clGame.c defines it and its accessors): file names, collision and the
 * two directions' placement tables. */
typedef struct CourseDir {
    void *finishLine;           /* 0x00 */
    Vec3f *startPos;            /* 0x04 */
    float startYaw;             /* 0x08 */
    void *bgmPath;              /* 0x0C */
    void *model[4];             /* 0x10 */
    void *modelTimer[4];        /* 0x20 */
    void *objectTable[4];       /* 0x30 */
    void *itemBoxes[4];         /* 0x40: clItemBoxManager placement table */
    void *coins[4];             /* 0x50: coin placement (GetCoinSpawnTable) */
    void *collision[4];         /* 0x60 */
} CourseDir;

typedef struct CourseData {
    void *pad_0;                 /* 0x000 */
    void *jointNames[4];        /* 0x004 */
    void *collisionBin[4];      /* 0x014 */
    CourseDir dir[2];           /* 0x024 */
    void *variantTable[4];      /* 0x104 */
} CourseData;

#endif /* GAME_TYPES_COURSEDATA_H */
