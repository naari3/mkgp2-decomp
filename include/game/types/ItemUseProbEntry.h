#ifndef GAME_TYPES_ITEMUSEPROBENTRY_H
#define GAME_TYPES_ITEMUSEPROBENTRY_H

#include "game/types/KartCond.h"

struct ItemUseProbEntry {
    KartCond cond;
    int rank;           /* the kart's race position, -1: any */
    float probability;
};

#endif /* GAME_TYPES_ITEMUSEPROBENTRY_H */
