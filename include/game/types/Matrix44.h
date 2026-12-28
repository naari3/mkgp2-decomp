#ifndef GAME_TYPES_MATRIX44_H
#define GAME_TYPES_MATRIX44_H

#ifdef __cplusplus
#include "game/types/math_fns.h"
#endif

/* A 4x4 float matrix (row major). KartMovement reads it as m[row][col],
 * CoinSystem walks it as v[16]. */
typedef struct Matrix44 Matrix44;
struct Matrix44 {
    union {
        float m[4][4];
        float v[16];
    };
#ifdef __cplusplus
    void Identity()
    {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                m[i][j] = 0.0f;
            }
        }
        m[3][3] = 1.0f;
        m[2][2] = 1.0f;
        m[1][1] = 1.0f;
        m[0][0] = 1.0f;
    }
    /* The same as Identity, over the flat array. */
    void Init()
    {
        for (int i = 0; i < 16; i++) {
            v[i] = 0.0f;
        }
        m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    }
    void Copy(const Matrix44 &o)
    {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                m[i][j] = o.m[i][j];
            }
        }
    }
    void SetTranslation(float x, float y, float z)
    {
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }
    void SetRotationX(float angle)
    {
        Identity();
        float c = cosf(angle);
        float s = sinf(angle);
        m[2][2] = c;
        m[2][1] = -s;
        m[1][2] = s;
        m[1][1] = c;
    }
    void SetRotationY(float angle)
    {
        Identity();
        float c = cos(angle);
        float s = sinf(angle);
        m[0][0] = c;
        m[0][2] = -s;
        m[2][0] = s;
        m[2][2] = c;
    }
    /* this = this * b */
    void Mul(const Matrix44 &b)
    {
        float r[16];
        float *t = r;
        int j;
        int n = 0;
        int i;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                float s = v[n + 0] * b.v[j];
                s += v[n + 1] * b.v[4 + j];
                s += v[n + 2] * b.v[8 + j];
                s += v[n + 3] * b.v[12 + j];
                t[n + j] = s;
            }
            n += 4;
        }
        for (i = 0; i < 16; i++) {
            v[i] = t[i];
        }
    }
#endif
};

#endif /* GAME_TYPES_MATRIX44_H */
