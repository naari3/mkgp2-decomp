#ifndef GAME_TYPES_MATRIX44_H
#define GAME_TYPES_MATRIX44_H

#ifdef __cplusplus
#include "game/types/math_fns.h"
#include "game/types/Vec.h"

/* The quaternion class, in the same header: KartMovement.cpp's out-of-line
 * copies of Matrix44's members stand in front of the speed curve functions,
 * and only ~Quatc, generated early, opens this header's .text there. */
struct Quatc {
    float x, y, z, w;
    Quatc() { x = y = z = w = 0.0f; }
    ~Quatc() {}
    void SetAxisAngle(const Vec &axis, float angle)
    {
        float half = 0.5f * angle;
        float az = axis.z, ay = axis.y, ax = axis.x;
        float s = sinf(half);
        x = ax * s;
        y = ay * s;
        z = az * s;
        w = cosf(half);
    }
};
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
    void Set(const Matrix44 &o)
    {
        for (int i = 0; i < 16; ++i) {
            v[i] = o.v[i];
        }
    }
    /* Turned by the matrix, without its translation. */
    void Rotate(Vec *out, const Vec &p) const
    {
        float z = p.z, y = p.y, x = p.x;
        out->x = m[0][0] * x + y * m[1][0] + z * m[2][0];
        out->y = m[0][1] * x + y * m[1][1] + z * m[2][1];
        out->z = x * m[0][2] + y * m[1][2] + z * m[2][2];
    }
    void TransformPoint(Vec *out, const Vec &p) const
    {
        float x = p.x, y = p.y, z = p.z;
        out->x = m[0][0] * x + y * m[1][0] + z * m[2][0] + m[3][0];
        out->y = m[0][1] * x + y * m[1][1] + z * m[2][1] + m[3][1];
        out->z = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    }
    void Scale(float scale)
    {
        for (int row = 0; row < 3; ++row) {
            v[row * 4] *= scale;
            v[row * 4 + 1] *= scale;
            v[row * 4 + 2] *= scale;
        }
    }
    void SetTranslation(float x, float y, float z)
    {
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }
    /* From a 3x4 matrix with the translation in its last column. */
    void SetTransposed(float (*src)[4])
    {
        Init();
        m[0][0] = src[0][0];
        m[1][0] = src[0][1];
        m[2][0] = src[0][2];
        m[3][0] = src[0][3];
        m[0][1] = src[1][0];
        m[1][1] = src[1][1];
        m[2][1] = src[1][2];
        m[3][1] = src[1][3];
        m[0][2] = src[2][0];
        m[1][2] = src[2][1];
        m[2][2] = src[2][2];
        m[3][2] = src[2][3];
    }
    void Translate(const Vec &v)
    {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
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
    void SetRotationZ(float angle)
    {
        Identity();
        float c = cosf(angle);
        float s = sinf(angle);
        m[0][0] = c;
        m[0][1] = s;
        m[1][1] = c;
        m[1][0] = -s;
    }
    void SetRotation(const Quatc &q)
    {
        float xx = q.x * q.x;
        float yy = q.y * q.y;
        float zz = q.z * q.z;
        float xy = q.x * q.y;
        float xz = q.x * q.z;
        float yz = q.y * q.z;
        float wx = q.w * q.x;
        float wy = q.w * q.y;
        float wz = q.w * q.z;
        m[0][0] = 1.0f - 2.0f * (yy + zz);
        m[1][0] = 2.0f * (xy - wz);
        m[2][0] = 2.0f * (xz + wy);
        m[0][1] = 2.0f * (xy + wz);
        m[1][1] = 1.0f - 2.0f * (xx + zz);
        m[2][1] = 2.0f * (yz - wx);
        m[0][2] = 2.0f * (xz - wy);
        m[1][2] = 2.0f * (yz + wx);
        m[2][2] = 1.0f - 2.0f * (xx + yy);
    }
    static float RowTimesColumn(const float *row, const float *column)
    {
        float value = row[0] * column[0];
        value += row[1] * column[4];
        value += row[2] * column[8];
        value += row[3] * column[12];
        return value;
    }
    /* this = this * b */
    Matrix44 &operator*=(const Matrix44 &b)
    {
        Matrix44 result;
        const float *row;
        const float *column;
        float *output = result.v;
        const float *right = b.v;
        int n = 0;
        for (int i = 0; i < 4; i++) {
            row = &v[n];
            column = right;
            for (int j = 0; j < 4; j++, column++) {
                float value = RowTimesColumn(row, column);
                output[n + j] = value;
            }
            n += 4;
        }
        for (int i = 0; i < 16; i++) {
            v[i] = result.v[i];
        }
        return *this;
    }
    /* Turned by `angle` about the y axis first: this = RotY(angle) * this */
    void RotateY(float angle)
    {
        Matrix44 rotation;
        rotation.SetRotationY(angle);
        rotation *= *this;
        *this = rotation;
    }
    /* The same about the x axis. */
    void RotateX(float angle)
    {
        Matrix44 rotation;
        rotation.SetRotationX(angle);
        rotation *= *this;
        *this = rotation;
    }
    /* The same about the z axis. */
    void RotateZ(float angle)
    {
        Matrix44 rotation;
        rotation.SetRotationZ(angle);
        rotation *= *this;
        *this = rotation;
    }
#endif
};

#ifdef __cplusplus
static inline void AccumulateProduct(float &value, float right, float left) {
    value += left * right;
}

/* a = a * b. For a matrix inside the kart: as Matrix44::operator*= the row
 * pointer starts at the member, here it starts at the kart. */
static inline void Multiply(Matrix44 *a, const Matrix44 *b) {
    Matrix44 product;
    float *out = product.v;
    const float *right = b->v;
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            float value = a->m[i][0] * right[j];
            AccumulateProduct(value, right[4 + j], a->m[i][1]);
            AccumulateProduct(value, right[8 + j], a->m[i][2]);
            AccumulateProduct(value, right[12 + j], a->m[i][3]);
            out[index + j] = value;
        }
        index += 4;
    }
    a->Set(product);
}
#endif

#endif /* GAME_TYPES_MATRIX44_H */
