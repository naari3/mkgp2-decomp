#ifndef GAME_TYPES_DEBRISBURST_H
#define GAME_TYPES_DEBRISBURST_H

#include "game/types/DebrisParticle.h"

struct Vec;
struct Vec3c;
struct DebrisVec;

typedef struct DebrisBurst DebrisBurst;
struct DebrisBurst {
    /* 0x000 */ unsigned char active;
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ DebrisParticle particles[15];
#ifdef __cplusplus
    DebrisBurst()
    {
        active = 0;
        for (int i = 0; i < 15; ++i) {
            particles[i].age = 0.0f;
        }
    }
    void Burst(const struct Vec *pos, float dx, float dy, float dz);
    void Start(const Vec3c &pos, const DebrisVec &direction);
#endif
};

#endif /* GAME_TYPES_DEBRISBURST_H */
