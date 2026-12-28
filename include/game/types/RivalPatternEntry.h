#ifndef GAME_TYPES_RIVALPATTERNENTRY_H
#define GAME_TYPES_RIVALPATTERNENTRY_H

#include "game/types/KartCond.h"

/* One row of the rival avoidance table (g_rivalPatterns): when the race and
 * kart match and the rival is closer than maxDistance,
 * RivalAvoidance_CalcPattern picks the row, and clEnemyRunInterface takes
 * its avoidance mode, timer and magnitude through the RivalPattern_Get*
 * getters. */
/* avoidMode: what clEnemyRunInterface does about the nearest kart. The
 * table uses RIVAL_SHIFT_AWAY, and RIVAL_PATH_TOWARD in rounds 6 and 7. */
enum RivalAvoidMode {
    RIVAL_NONE = -1,
    RIVAL_SHIFT_TOWARD = 0, /* lateral offset to the rival's side */
    RIVAL_SHIFT_AWAY = 1,   /* lateral offset to the other side */
    RIVAL_PATH_TOWARD = 2,  /* change to the nearest path on the rival's side */
    RIVAL_PATH_AWAY = 3     /* change to the nearest path on the other side */
};

typedef struct RivalPatternEntry {
    KartCond cond;
    int rank;           /* the kart's race position, -1: any */
    float maxDistance;
    int rivalGroup;     /* 0: the nearest kart is a player, 1: a computer kart, -1: any */
    int avoidMode;      /* RivalAvoidMode */
    int avoidTimer;
    float magnitude;
} RivalPatternEntry;

#endif /* GAME_TYPES_RIVALPATTERNENTRY_H */
