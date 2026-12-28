#ifndef GAME_MATRIX44INLINE_H
#define GAME_MATRIX44INLINE_H
/*
 * Mtx44Concat, for CarBodyDamage: Matrix44::operator*= gives other registers
 * there. Everything else that stood here is a member of Matrix44 now.
 */
#include "game/types/Matrix44.h"
#include "game/types/math_fns.h"
#include "game/types/struct_copy.h"

/* out = a * b; out may be a or b. */
static inline void Mtx44Concat(Matrix44 *out, const Matrix44 *a, const Matrix44 *b)
{
    float tmp[16];
    float *m;
    int k, i, j;
    if (out == a || out == b) m = tmp;
    else m = out->v;
    k = 0;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            float sum = a->v[k] * b->v[j];
            sum += a->v[k + 1] * b->v[4 + j];
            sum += a->v[k + 2] * b->v[8 + j];
            sum += a->v[k + 3] * b->v[12 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; ++i) out->v[i] = tmp[i];
    }
}

#endif /* GAME_MATRIX44INLINE_H */
