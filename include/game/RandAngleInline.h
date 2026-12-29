#ifndef GAME_RANDANGLEINLINE_H
#define GAME_RANDANGLEINLINE_H

/* A random angle, its range given in degrees. */

#include "game/DegToRad.h"
#include "game/MathLib.h"

static inline float Rand_Angle(float low, float high) {
    return DEG_TO_RAD(Rand_RangeFloat(low, high));
}

#endif /* GAME_RANDANGLEINLINE_H */
