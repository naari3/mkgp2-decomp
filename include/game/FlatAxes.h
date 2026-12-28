#ifndef GAME_FLATAXES_H
#define GAME_FLATAXES_H

#include "game/types/Vec.h"
#include "game/types/mtx_fns.h"

/* The kart's right and forward axes in the ground plane and the direction
 * `delta`, all of length one. */
static inline void GetFlatAxes(float (*matrix)[4], Vec &delta, Vec &right, Vec &forward) {
    right.x = matrix[0][0];
    right.y = 0.0f;
    right.z = matrix[2][0];
    forward.x = matrix[0][2];
    forward.y = 0.0f;
    forward.z = matrix[2][2];
    PSVECNormalize(&delta, &delta);
    PSVECNormalize(&right, &right);
    PSVECNormalize(&forward, &forward);
}

#endif /* GAME_FLATAXES_H */
