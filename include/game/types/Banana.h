#ifndef GAME_TYPES_BANANA_H
#define GAME_TYPES_BANANA_H

#include "game/types/Vec.h"

/* Banana::state: a course banana (BananaField) lies until a kart hits it,
 * then bounces away and fades for 20 frames and is gone for the race. */
enum BananaState {
    BANANA_IDLE = 0,
    BANANA_HIT = 1,
    BANANA_GONE = 2
};

/* One banana of a BananaField: its state, where it lies, its turn, and a
 * timer. */
typedef struct Banana {
    int state; /* BananaState */
    Vec pos;
    float angle;
    float timer;
} Banana;

#endif /* GAME_TYPES_BANANA_H */
