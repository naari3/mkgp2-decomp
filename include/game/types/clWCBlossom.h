#ifndef GAME_TYPES_CLWCBLOSSOM_H
#define GAME_TYPES_CLWCBLOSSOM_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct ParticleDirection;
struct ObjParticle;

/* Falling blossoms (objview/clWCBlossom.cpp). */
struct clWCBlossom : clMapEffectParts {
    clNormal3D *model;
    ParticleDirection *directions;
    ObjParticle *particles;
    int positionRandom, spinRandom, phaseRandom, cooldownRandom, velocityRandom;
    clWCBlossom();
    virtual ~clWCBlossom();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLWCBLOSSOM_H */
