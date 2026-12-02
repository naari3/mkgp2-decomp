#include "game/MathInline.h"

struct Vec {
    float x, y, z;
    Vec(float px, float py, float pz) : x(px), y(py), z(pz) {}
    ~Vec() {}
};

#include "game/types/V3.h"

#include "game/types/KartMove.h"

extern "C" {
extern double atan2(double y, double x);
}

static inline void SetV3(V3 *d, float x, float y, float z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

extern "C" void KartMovement_SetRotation(KartMove *k, float *m) {
    int i;
    float tx = k->mtx[12];
    float ty = k->mtx[13];
    float tz = k->mtx[14];
    for (i = 0; i < 16; i++) {
        k->mtx[i] = m[i];
    }
    k->mtx[12] = tx;
    k->mtx[13] = ty;
    k->mtx[14] = tz;
    Vec dir(k->mtx[8], 0.0f, k->mtx[10]);
    float len = MathInline_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    if (len <= 0.0f) {
        dir.z = 0.0f;
        dir.y = 0.0f;
        dir.x = 0.0f;
    } else {
        float inv = 1.0f / len;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }
    k->yaw = 57.29577951308232 * (float)atan2(dir.x, dir.z);
}
