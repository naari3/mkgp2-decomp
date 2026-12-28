#ifndef GAME_TYPES_DEBRISBURST_H
#define GAME_TYPES_DEBRISBURST_H

#include "game/types/DebrisParticle.h"

struct Vec;
struct Vec3c;

/* Pieces of a broken item box. */
enum { DEBRIS_PIECES = 15 };

typedef struct DebrisBurst DebrisBurst;
struct DebrisBurst {
    /* 0x000 */ unsigned char active;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ DebrisParticle particles[DEBRIS_PIECES];
    DebrisBurst()
    {
        active = 0;
        for (int i = 0; i < DEBRIS_PIECES; ++i) {
            particles[i].age = 0.0f;
        }
    }
    void Burst(const struct Vec *pos, float dx, float dy, float dz);
    void Start(const Vec3c &pos, const struct Vec &direction);

    int Draw();
};

#endif /* GAME_TYPES_DEBRISBURST_H */
