#ifndef GAME_TYPES_VEC3C_H
#define GAME_TYPES_VEC3C_H

#include "game/types/Vec.h"
#include "game/MathInline.h"

/* The game's vector class: a Vec with constructors and an empty destructor.
 * The destructor is weak (0x80036E40, the copy of QuadFrame.cpp): every unit
 * that has a local or a member of this type emits a copy and names it in
 * its exception tables. Copies from a Vec or another Vec3c copy the base
 * as a block (three words), the three-float constructor stores floats.
 * C++ only. */
struct Vec3c : Vec {
    Vec3c() {}
    Vec3c(float px, float py, float pz) { x = px; y = py; z = pz; }
    Vec3c(const Vec &v) : Vec(v) {}
    Vec3c(const Vec3c &v) : Vec(v) {}
    ~Vec3c() {}
    void Set(float px, float py, float pz) { x = px; y = py; z = pz; }
    void Scale(float s) { x *= s; y *= s; z *= s; }
    void Add(const Vec &v) { x += v.x; y += v.y; z += v.z; }
    void Sub(const Vec &v) { x -= v.x; y -= v.y; z -= v.z; }
    float Dot(const Vec &v) const
    {
        float xx = x * v.x;
        float yy = y * v.y;
        float zz = z * v.z;
        return zz + (xx + yy);
    }
    /* this = v x this; returns the sum of the new components. */
    float Cross(const Vec &v)
    {
        const Vec &b = v;
        float cx = b.y * z - b.z * y;
        float cy = b.z * x - b.x * z;
        float cz = b.x * y - b.y * x;
        float sum = cx + cy + cz;
        Set(cx, cy, cz);
        return sum;
    }
    float Length() const { return sqrtf(Dot(*this)); }
    float Normalize()
    {
        float len = sqrtf(Dot(*this));
        if (len <= 0.0f) {
            x = y = z = 0.0f;
            return 0.0f;
        } else {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        }
        return len;
    }
};

/* Vector operations on a Vec, inline like the rest of the class. In
 * KartMovement::PhysicsStep, a long function, the compiler's limit for one
 * inline call is 128, so the calls there stay calls and one copy is generated
 * behind that function; short callers have them expanded. */
extern "C" {
static inline void SetVec(Vec *d, float x, float y, float z) { d->x = x; d->y = y; d->z = z; }
/* out = a x b; out may be a or b. */
static inline void CrossVec(Vec *out, const Vec *a, const Vec *b) {
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

inline float Car_Vec3Length(const Vec *v) {
    float len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    return len;
}

inline float Car_Vec3Normalize(Vec *v) {
    float len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (len <= 0.0f) {
        v->x = v->y = v->z = 0.0f;
        return 0.0f;
    } else {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
    return len;
}
}

#endif /* GAME_TYPES_VEC3C_H */
