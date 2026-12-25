#ifndef GAME_KARTMOVE_KARTMATRIX_H
#define GAME_KARTMOVE_KARTMATRIX_H

/* Kart physics 4x4 matrix operations (inline functions, see types/Vec3c.h). */
#include "game/types/Vec3.h"
#include "game/types/Matrix44.h"
#include "game/types/Mtx44S.h"
#include "game/MathInline.h"

/* A quaternion; zero until SetAxisAngle. */
struct MovementQuat {
    float x, y, z, w;
    MovementQuat() { x = y = z = w = 0.0f; }
    ~MovementQuat() {}
};

extern "C" {

inline void Car_Mtx44TransformPoint(const Matrix44 *a, Vec3 *out, const Vec3 *v) {
    float vx = v->x;
    float vy = v->y;
    float vz = v->z;
    out->x = a->m[0][0] * vx + vy * a->m[1][0] + vz * a->m[2][0] + a->m[3][0];
    out->y = a->m[0][1] * vx + vy * a->m[1][1] + vz * a->m[2][1] + a->m[3][1];
    out->z = vx * a->m[0][2] + vy * a->m[1][2] + vz * a->m[2][2] + a->m[3][2];
}

/* Alias-safe 4x4 product (out may be a or b), result through a scratch buffer. */
static inline void Mtx44S_Mul(Mtx44S *out, const Mtx44S *a, const Mtx44S *b) {
    float tmp[16];
    float *m;
    int k;
    int i;
    int j;

    if (out == a || out == b) {
        m = tmp;
    } else {
        m = out->v;
    }
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            float sum = a->v[k + 0] * b->v[0 * 4 + j];
            sum += a->v[k + 1] * b->v[1 * 4 + j];
            sum += a->v[k + 2] * b->v[2 * 4 + j];
            sum += a->v[k + 3] * b->v[3 * 4 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; i++) {
            out->v[i] = tmp[i];
        }
    }
}

inline void Car_Mtx44PreRotateY(Matrix44 *a, float angle) {
    Mtx44S rot;
    Mtx44S *dst = (Mtx44S *)a;
    float c;
    float s;
    int i;

    for (i = 0; i < 16; i++) {
        rot.v[i] = 0.0f;
    }
    rot.v[0] = rot.v[5] = rot.v[10] = rot.v[15] = 1.0f;
    c = (float)cos(angle);
    s = (float)sin(angle);
    rot.v[0] = c;
    rot.v[8] = s;
    rot.v[10] = c;
    rot.v[2] = -s;
    Mtx44S_Mul(&rot, &rot, dst);
    *dst = rot;
}
}

#endif /* GAME_KARTMOVE_KARTMATRIX_H */
