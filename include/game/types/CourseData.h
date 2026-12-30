#ifndef GAME_TYPES_COURSEDATA_H
#define GAME_TYPES_COURSEDATA_H

#include "game/types/Vec.h"

/* One row of the per-course table g_courseParamTable[cup][longRound]
 * (clGame.cpp defines it and its accessors): file names, collision and the
 * two directions' placement tables. */
struct CourseDir {
    Vec *finishLine;            /* 0x00: its two ends */
    Vec *startPos;            /* 0x04 */
    float startYaw;             /* 0x08 */
    const char *autoDrivePath;              /* 0x0C */
    const char *model[4];             /* 0x10 */
    const char *modelTimer[4];        /* 0x20 */
    struct CourseObject *objectTable[4];        /* 0x30 */
    struct SpawnRow *itemBoxes[4];     /* 0x40: clItemBoxManager placement table */
    void *coins[4];             /* 0x50: coin placement; nothing reads it (GetCoinSpawnTable reads g_courseCoinTables) */
    const char *collision[4];         /* 0x60 */
};

struct CourseData {
    const char *name;                  /* 0x000: "MR_highway : short" and so on; nothing reads it */
    const char **jointNames[4];       /* 0x004 */
    const char *lightArchive[4];      /* 0x014: the lights .dat by variant (clMap::Load, GetCollisionBinFilename) */
    CourseDir dir[2];           /* 0x024 */
    const char *variantTable[4];      /* 0x104: the shade .dat (ShadowAreaMgr) by variant */
};

#endif /* GAME_TYPES_COURSEDATA_H */
