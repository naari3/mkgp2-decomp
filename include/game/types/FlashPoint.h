#ifndef GAME_TYPES_FLASHPOINT_H
#define GAME_TYPES_FLASHPOINT_H

#include "game/types/Vec.h"

typedef struct FlashPoint {
    Vec pos;
    unsigned char used;
} FlashPoint;

#endif /* GAME_TYPES_FLASHPOINT_H */
