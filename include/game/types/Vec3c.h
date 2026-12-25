#ifndef GAME_TYPES_VEC3C_H
#define GAME_TYPES_VEC3C_H

#include "game/types/Vec3.h"

/* The game's vector class: a Vec3 with constructors and an empty destructor.
 * The destructor is the shared weak Vec3c_Dtor (0x80036E40): every unit
 * that has a local or a member of this type emits a copy and names it in
 * its exception tables. Copies from a Vec3 or another Vec3c copy the base
 * as a block (three words), the three-float constructor stores floats.
 * C++ only.
 * VEC3C_PLAIN: a unit that has taken Vec3.h in a C region (car.cpp,
 * ShadowBillboard.c) has Vec3 as a C struct, which cannot be a base class;
 * it uses the plain form. */
#ifdef VEC3C_PLAIN
struct Vec3c {
    float x, y, z;
    Vec3c() {}
    Vec3c(float px, float py, float pz) : x(px), y(py), z(pz) {}
    ~Vec3c() {}
    void Set(float px, float py, float pz) { x = px; y = py; z = pz; }
};
#else
struct Vec3c : Vec3 {
    Vec3c() {}
    Vec3c(float px, float py, float pz) { x = px; y = py; z = pz; }
    Vec3c(const Vec3 &v) : Vec3(v) {}
    Vec3c(const Vec3c &v) : Vec3(v) {}
    ~Vec3c() {}
    void Set(float px, float py, float pz) { x = px; y = py; z = pz; }
};

/* Vector operations on a Vec3, inline like the rest of the class. In
 * KartMovement_PhysicsStep, a long function, the compiler's limit for one
 * inline call is 128, so the calls there stay calls and one copy is generated
 * behind that function; short callers have them expanded. */
#include "game/MathInline.h"
extern "C" {
static inline void SetVec(Vec3 *d, float x, float y, float z) { d->x = x; d->y = y; d->z = z; }

inline float Car_Vec3CrossInPlace(Vec3 *a, const Vec3 *b) {
    const Vec3 &v = *b;
    float x = v.y * a->z - v.z * a->y;
    float y = v.z * a->x - v.x * a->z;
    float z = v.x * a->y - v.y * a->x;
    float sum = x + y + z;
    SetVec(a, x, y, z);
    return sum;
}

inline float Car_Vec3Length(const Vec3 *v) {
    volatile float y;
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0.0f) {
        double guess = __frsqrte(len);
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        y = (float)(len * guess);
        len = y;
    }
    return len;
}

inline float Car_Vec3Normalize(Vec3 *v) {
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len > 0.0f) {
        volatile float y;
        double guess = __frsqrte(len);
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        guess = 0.5 * guess * (3.0 - len * (guess * guess));
        y = (float)(len * guess);
        len = y;
    }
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

/* A Vec3 with a destructor of its own (KartMovement's MovementState); it is in
 * the image next to the operations above. Deriving from Vec3 (rather than
 * declaring x, y, z itself) keeps a copy of the kart a word copy
 * (docs/thread_tips.md, KartMovement's implicit copy). */
struct CarTrivial : Vec3 {
    CarTrivial() {}
    ~CarTrivial() {}
};
#endif

#endif /* GAME_TYPES_VEC3C_H */
