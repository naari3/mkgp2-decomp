#ifndef GAME_TYPES_QUATC_H
#define GAME_TYPES_QUATC_H

/* The quaternion class beside Vec3c: its only copy in the image is the weak
 * destructor. C++ only. */
struct Quatc {
    float x, y, z, w;
    Quatc() { x = y = z = w = 0.0f; }
    ~Quatc() {}
};

#endif /* GAME_TYPES_QUATC_H */
