#ifndef GAME_TYPES_LATERALOFFSETENTRY_H
#define GAME_TYPES_LATERALOFFSETENTRY_H

#include "game/types/PathCond.h"

typedef struct LateralOffsetEntry {
    PathCond cond;
    int rank;           /* the kart's race position, -1: any */
    float magnitude;
    int pad_10;
} LateralOffsetEntry;

#endif /* GAME_TYPES_LATERALOFFSETENTRY_H */
