#ifndef GAME_TYPES_BANANA_H
#define GAME_TYPES_BANANA_H

#include "game/types/Vec.h"

typedef struct Banana {
    int state;
    Vec pos;
    float angle;
    float timer;
} Banana;

#endif /* GAME_TYPES_BANANA_H */
