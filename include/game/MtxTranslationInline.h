#ifndef GAME_MTXTRANSLATIONINLINE_H
#define GAME_MTXTRANSLATIONINLINE_H

/* Reading the translation column of a 3x4 matrix, as the demo and map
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

#endif /* GAME_MTXTRANSLATIONINLINE_H */
