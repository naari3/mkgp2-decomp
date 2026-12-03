#ifndef GAME_TYPES_RIVALPATTERNENTRY_H
#define GAME_TYPES_RIVALPATTERNENTRY_H

#include "game/types/KartCond.h"

/* One row of the rival avoidance table (g_rivalPatterns): when the race and
 * kart match and the rival is closer than maxDistance,
 * RivalAvoidance_CalcPattern picks the row, and clEnemyRunInterface takes
 * its avoidance mode, timer and magnitude through the RivalPattern_Get*
 * getters. */
typedef struct RivalPatternEntry {
    KartCond cond;
    int kart;           /* -1: any */
    float maxDistance;
    int group;          /* -1: any */
    int avoidMode;
    int avoidTimer;
    float magnitude;
} RivalPatternEntry;

#endif /* GAME_TYPES_RIVALPATTERNENTRY_H */
