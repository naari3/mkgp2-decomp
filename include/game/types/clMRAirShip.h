#ifndef GAME_TYPES_CLMRAIRSHIP_H
#define GAME_TYPES_CLMRAIRSHIP_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct AirShipPathState;

/* The MR course's airship (objview/clMRAirShip.cpp). */
struct clMRAirShip : clMapEffectParts {
    clNormal3D *object;
    AirShipPathState *paths;
    float rotation, phase, phase2;
    clMRAirShip();
    virtual ~clMRAirShip();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLMRAIRSHIP_H */
