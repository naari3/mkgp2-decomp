#ifndef GAME_MATRIX44INLINE_H
#define GAME_MATRIX44INLINE_H
/*
 * The 4x4 matrix helpers that CoinSystem, CarBodyDamage and clItemBox each
 * carried as their own inline copies (row vectors, translation in v[12..14]).
 * cos and sin must be declared before this point. Include only where used:
 * an inline in a widely included header shifts other TUs' @N extab names.
 */
#include "game/types/Matrix44.h"
#include "game/types/struct_copy.h"

static inline void Mtx44Identity(Matrix44 *m)
{
    int i;
    for (i = 0; i < 16; ++i) m->v[i] = 0.0f;
    m->v[0] = m->v[5] = m->v[10] = m->v[15] = 1.0f;
}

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

static inline float Mtx44Cos(float angle) { return (float)cos(angle); }
static inline float Mtx44Sin(float angle) { return (float)sin(angle); }

/* out = RotY(angle) * in */
static inline void Mtx44RotateY(Matrix44 *out, const Matrix44 *in, float angle)
{
    Matrix44 rot;
    float c, s;
    Mtx44Identity(&rot);
    c = Mtx44Cos(angle);
    s = Mtx44Sin(angle);
    rot.v[0] = c; rot.v[8] = s; rot.v[10] = c; rot.v[2] = -s;
    Mtx44Concat(&rot, &rot, in);
    STRUCT_COPY(out, &rot);
}

/* out = RotX(angle) * in */
static inline void Mtx44RotateX(Matrix44 *out, const Matrix44 *in, float angle)
{
    Matrix44 rot;
    float c, s;
    Mtx44Identity(&rot);
    c = Mtx44Cos(angle);
    s = Mtx44Sin(angle);
    rot.v[10] = c; rot.v[6] = s; rot.v[5] = c; rot.v[9] = -s;
    Mtx44Concat(&rot, &rot, in);
    STRUCT_COPY(out, &rot);
}

static inline void Mtx44SetTranslation(Matrix44 *m, float x, float y, float z)
{
    m->v[12] = x; m->v[13] = y; m->v[14] = z;
}

#endif /* GAME_MATRIX44INLINE_H */
