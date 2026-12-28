#ifndef GAME_TYPES_ITEMUSEPROBENTRY_H
#define GAME_TYPES_ITEMUSEPROBENTRY_H

#include "game/types/KartCond.h"

typedef struct ItemUseProbEntry {
    KartCond cond;
    int rank;           /* the kart's race position, -1: any */
    float probability;
} ItemUseProbEntry;

#endif /* GAME_TYPES_ITEMUSEPROBENTRY_H */
