#ifndef GAME_TYPES_CLWCBLOSSOM_H
#define GAME_TYPES_CLWCBLOSSOM_H

#include "game/types/clMapEffectParts.h"
#include "game/types/Vec3f.h"

struct clNormal3D;

/* The wind a petal is blown by, and frames until it changes. */
struct BlossomWind {
    Vec3f direction;
    int cooldown;
};

/* One falling petal. */
struct BlossomPetal {
    float age;
    Vec3f position;
    Vec3f rotation;
    float ageStep;
    float alpha;
    Vec3f velocity;
    Vec3f spin;
    float sway;
    float phase;
    float phaseStep;
};

/* A line petals start from, per course variant. */
struct BlossomEmitter {
    Vec3f start;
    Vec3f end;
};

/* Falling blossoms (objview/clWCBlossom.cpp). */
struct clWCBlossom : clMapEffectParts {
    clNormal3D *model;
    BlossomWind *directions;
    BlossomPetal *particles;
    int positionRandom, spinRandom, phaseRandom, cooldownRandom, velocityRandom;
    clWCBlossom();
    virtual ~clWCBlossom();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLWCBLOSSOM_H */
