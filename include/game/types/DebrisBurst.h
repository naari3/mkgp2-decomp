#ifndef GAME_TYPES_DEBRISBURST_H
#define GAME_TYPES_DEBRISBURST_H

#include "game/types/DebrisParticle.h"

#ifdef __cplusplus
extern "C" const float lbl_806D29A8;
#endif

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
            particles[i].age = lbl_806D29A8;
        }
    }
#endif
};

#endif /* GAME_TYPES_DEBRISBURST_H */
