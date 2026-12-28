#ifndef GAME_TYPES_COURSEDATA_H
#define GAME_TYPES_COURSEDATA_H

#include "game/types/Vec.h"

/* One row of the per-course table g_courseParamTable[cup][longRound]
 * (clGame.cpp defines it and its accessors): file names, collision and the
 * two directions' placement tables. */
typedef struct CourseDir {
    float *finishLine;          /* 0x00: two points, x y z each */
    Vec *startPos;            /* 0x04 */
    float startYaw;             /* 0x08 */
    const char *autoDrivePath;              /* 0x0C */
    const char *model[4];             /* 0x10 */
    const char *modelTimer[4];        /* 0x20 */
    struct CourseObject *objectTable[4];        /* 0x30 */
    struct SpawnRow *itemBoxes[4];     /* 0x40: clItemBoxManager placement table */
    void *coins[4];             /* 0x50: coin placement (GetCoinSpawnTable) */
    const char *collision[4];         /* 0x60 */
} CourseDir;

typedef struct CourseData {
    const char *pad_0;                 /* 0x000 */
    const char **jointNames[4];       /* 0x004 */
    const char *collisionBin[4];      /* 0x014 */
    CourseDir dir[2];           /* 0x024 */
    const char *variantTable[4];      /* 0x104 */
} CourseData;

#endif /* GAME_TYPES_COURSEDATA_H */
