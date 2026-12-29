#ifndef GAME_SPEED_CURVES_H
#define GAME_SPEED_CURVES_H

#include "game/Kmh.h"

/* A table some shared header defined as a static const, so every unit that
 * included it carries its own copy at the start of (or inside) its .rodata:
 * three scales, then 18 rows of seven (x, y) points, twelve rows at 240 km/h
 * and six at 300. Most units never read it. */
static const float sSpeedCurves[255] = {
    1.0f, 0.7f, 0.9f,
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(240.0f), 1000.0f, KMH(240.0f), 2000.0f, KMH(240.0f), 3000.0f, KMH(240.0f), 4000.0f, KMH(240.0f), 5000.0f, KMH(240.0f),
    0.0f, 0.0f, 500.0f, KMH(300.0f), 1000.0f, KMH(300.0f), 2000.0f, KMH(300.0f), 3000.0f, KMH(300.0f), 4000.0f, KMH(300.0f), 5000.0f, KMH(300.0f),
    0.0f, 0.0f, 500.0f, KMH(300.0f), 1000.0f, KMH(300.0f), 2000.0f, KMH(300.0f), 3000.0f, KMH(300.0f), 4000.0f, KMH(300.0f), 5000.0f, KMH(300.0f),
    0.0f, 0.0f, 500.0f, KMH(300.0f), 1000.0f, KMH(300.0f), 2000.0f, KMH(300.0f), 3000.0f, KMH(300.0f), 4000.0f, KMH(300.0f), 5000.0f, KMH(300.0f),
    0.0f, 0.0f, 500.0f, KMH(300.0f), 1000.0f, KMH(300.0f), 2000.0f, KMH(300.0f), 3000.0f, KMH(300.0f), 4000.0f, KMH(300.0f), 5000.0f, KMH(300.0f),
    0.0f, 0.0f, 500.0f, KMH(300.0f), 1000.0f, KMH(300.0f), 2000.0f, KMH(300.0f), 3000.0f, KMH(300.0f), 4000.0f, KMH(300.0f), 5000.0f, KMH(300.0f),
    0.0f, 0.0f, 500.0f, KMH(300.0f), 1000.0f, KMH(300.0f), 2000.0f, KMH(300.0f), 3000.0f, KMH(300.0f), 4000.0f, KMH(300.0f), 5000.0f, KMH(300.0f)
};

#endif
