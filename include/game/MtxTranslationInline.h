#ifndef GAME_MTXTRANSLATIONINLINE_H
#define GAME_MTXTRANSLATIONINLINE_H

/* Reading the columns of a 3x4 matrix, as the demo and map
 * effect code repeats it. In its own header so that only its users carry
 * the inline. */

#include "game/types/Vec.h"

/* The matrix's translation (its fourth column). */
static inline void Mtx_GetTranslation(Vec *out, float m[3][4])
{
    out->x = m[0][3];
    out->y = m[1][3];
    out->z = m[2][3];
}

/* The directions its x, y and z axes point in (columns 1 to 3, with the
 * matrix's scale). */
static inline void Mtx_GetAxisX(Vec *out, float m[3][4])
{
    out->x = m[0][0];
    out->y = m[1][0];
    out->z = m[2][0];
}

static inline void Mtx_GetAxisY(Vec *out, float m[3][4])
{
    out->x = m[0][1];
    out->y = m[1][1];
    out->z = m[2][1];
}

static inline void Mtx_GetAxisZ(Vec *out, float m[3][4])
{
    out->x = m[0][2];
    out->y = m[1][2];
    out->z = m[2][2];
}

/* Puts the matrix at `pos`; the rest of it stays. */
static inline void Mtx_SetTranslation(float (*m)[4], const Vec &pos) {
    m[0][3] = pos.x;
    m[1][3] = pos.y;
    m[2][3] = pos.z;
}

 #endif /* GAME_MTXTRANSLATIONINLINE_H */
