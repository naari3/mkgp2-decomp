#ifndef GAME_TYPES_CLWCBLOSSOM_H
#define GAME_TYPES_CLWCBLOSSOM_H

#include "game/types/clMapEffectParts.h"
#include "game/types/Vec.h"

struct clNormal3D;

/* The wind a petal is blown by, and frames until it changes. */
struct BlossomWind {
    Vec direction;
    int cooldown;
};

/* One falling petal. */
struct BlossomPetal {
    float age;
    Vec position;
    Vec rotation;
    float ageStep;
    float alpha;
    Vec velocity;
    Vec spin;
    float sway;
    float phase;
    float phaseStep;
};

/* A line petals start from, per course variant. */
struct BlossomEmitter {
    Vec start;
    Vec end;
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
    BlossomPetal *FindFreeParticle();
    float PositionRandom(float scale, float base);
    float VelocityRandom(float scale, float base);
    float SpinRandom(float scale, float base);
    float PhaseRandom(float scale, float base);
};

#endif /* GAME_TYPES_CLWCBLOSSOM_H */
