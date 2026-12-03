#ifndef GAME_TYPES_CLPCGRASS_H
#define GAME_TYPES_CLPCGRASS_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;

/* The PC course's grass (objview/clPCGrass.cpp). */
struct clPCGrass : clMapEffectParts {
    virtual ~clPCGrass();
    virtual void Update();
    virtual void Draw();
    clNormal3D **models;
    int count;
    float angle;
    clPCGrass();
};

#endif /* GAME_TYPES_CLPCGRASS_H */
