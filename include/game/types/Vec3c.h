#ifndef GAME_TYPES_VEC3C_H
#define GAME_TYPES_VEC3C_H

/* A float triple with an empty inline ctor and dtor (the dtor is the
 * shared weak dtor_80036E40). C++ only. */
struct Vec3c {
    float x, y, z;
    Vec3c() {}
    Vec3c(float px, float py, float pz) : x(px), y(py), z(pz) {}
    ~Vec3c() {}
};

#endif /* GAME_TYPES_VEC3C_H */
