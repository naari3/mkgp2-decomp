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
#ifdef VEC3C_CTOR_OUT_OF_LINE
    Vec3c(); /* clPlaneHitManager.cpp defines the linked copy */
#else
    Vec3c() {}
#endif
    Vec3c(float px, float py, float pz) { x = px; y = py; z = pz; }
    Vec3c(const Vec3 &v) : Vec3(v) {}
    Vec3c(const Vec3c &v) : Vec3(v) {}
    ~Vec3c() {}
    void Set(float px, float py, float pz) { x = px; y = py; z = pz; }
};
#endif

#endif /* GAME_TYPES_VEC3C_H */
