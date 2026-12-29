#ifndef GAME_TYPES_PATHVARIANTENTRY_H
#define GAME_TYPES_PATHVARIANTENTRY_H

#include "game/types/KartCond.h"

struct PathVariantEntry {
    KartCond cond;
    int rank;           /* the kart's race position, -1: any */
    int variantA;
    int variantB;
};

#endif /* GAME_TYPES_PATHVARIANTENTRY_H */
