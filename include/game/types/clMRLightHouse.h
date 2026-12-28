#ifndef GAME_TYPES_CLMRLIGHTHOUSE_H
#define GAME_TYPES_CLMRLIGHTHOUSE_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;

/* The MR course's lighthouse beam (objview/clMRLightHouse.cpp). */
struct clMRLightHouse : clMapEffectParts {
    clNormal3D *model;
    float rot;
    clMRLightHouse();
    virtual ~clMRLightHouse();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLMRLIGHTHOUSE_H */
