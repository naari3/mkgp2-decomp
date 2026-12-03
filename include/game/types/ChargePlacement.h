#ifndef GAME_TYPES_CHARGEPLACEMENT_H
#define GAME_TYPES_CHARGEPLACEMENT_H

#include "game/types/Vec.h"

/* Where the boost charge icon sits on a character's kart, and its size. */
typedef struct ChargePlacement {
    Vec offset;
    Vec scale;
} ChargePlacement;

#endif /* GAME_TYPES_CHARGEPLACEMENT_H */
