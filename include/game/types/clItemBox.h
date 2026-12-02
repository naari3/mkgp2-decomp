#ifndef GAME_TYPES_CLITEMBOX_H
#define GAME_TYPES_CLITEMBOX_H

#include "game/types/DebrisBurst.h"
#include "game/types/Vec3f.h"

typedef struct clItemBox clItemBox;
#ifdef __cplusplus
#include "game/types/pmf.h"
PMF_TYPE(clItemBoxStep, clItemBox, int, ());
#else
typedef struct clItemBoxStep {
    int thisDelta;
    int vtableOffset;
    union {
        void *function;
        int vptrOffset;
    } target;
} clItemBoxStep;
#endif

struct clItemBox {
    float baseHeight;
    DebrisBurst *debris;
    Vec3f position;
    float rotation;
    clItemBoxStep step;
    int state;
    float phase;
    float timer;
    float scale;
#ifdef __cplusplus
    int PopOut();
    int Bobbing();
    int Debris();
    int Idle();
#endif
};

#endif /* GAME_TYPES_CLITEMBOX_H */
