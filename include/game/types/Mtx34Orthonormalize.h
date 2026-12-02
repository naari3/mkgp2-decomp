#ifndef GAME_TYPES_MTX34ORTHONORMALIZE_H
#define GAME_TYPES_MTX34ORTHONORMALIZE_H
/* Mtx34_Orthonormalize (0x80064920), defined in a header in the original:
 * ShadowBillboard.c (-sym on) generates it first but places it last. */
#pragma cplusplus on
#pragma exceptions on

struct OrthoVec {
    float x, y, z;
    OrthoVec(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    ~OrthoVec() {}
    OrthoVec &operator=(const OrthoVec &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    float Dot(const OrthoVec &o) const {
        float xx = x * o.x;
        float yy = y * o.y;
        float zz = z * o.z;
        return zz + (xx + yy);
    }
    void Cross(const OrthoVec &a, const OrthoVec &b) {
        float cx = a.y * b.z - a.z * b.y;
        float cy = a.z * b.x - a.x * b.z;
        float cz = a.x * b.y - a.y * b.x;
        x = cx;
        y = cy;
        z = cz;
    }
    void Normalize() {
        float len = MathInline_sqrtf(Dot(*this));
        if (len <= 0.0f) {
            z = 0.0f;
            y = 0.0f;
            x = 0.0f;
        } else {
            float s = 1.0f / len;
            x *= s;
            y *= s;
            z *= s;
        }
    }
};

extern "C" void Mtx34_Orthonormalize(float (*m)[4]) {
    OrthoVec x(m[0][0], m[0][1], m[0][2]);
    OrthoVec y(m[1][0], m[1][1], m[1][2]);
    OrthoVec z(m[2][0], m[2][1], m[2][2]);

    y = x;
    y.Cross(z, y);
    x = z;
    x.Cross(y, x);
    x.Normalize();
    y.Normalize();
    z.Normalize();
    m[0][0] = x.x;
    m[0][1] = x.y;
    m[0][2] = x.z;
    m[1][0] = y.x;
    m[1][1] = y.y;
    m[1][2] = y.z;
    m[2][0] = z.x;
    m[2][1] = z.y;
    m[2][2] = z.z;
}

#pragma exceptions reset
#pragma cplusplus reset
#endif
