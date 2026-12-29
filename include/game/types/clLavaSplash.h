#ifndef GAME_TYPES_CLLAVASPLASH_H
#define GAME_TYPES_CLLAVASPLASH_H

#include "game/types/Vec.h"
#include "game/types/clMapEffectParts.h"

struct clNormal3D;

struct LavaSpark {
    Vec pos;
    Vec vel;
    float scale;    /* the drop's size (0.1 of the burst's) */
    float gravity;
};

struct LavaSparkBurst {
    unsigned char active;
    char pad01[0x3];
    float t;
    Vec pos;
    float size;
    float scale;
    unsigned char visible;
    char pad1D[0x3];
    LavaSpark sparks[10];
};

/* 30 lava splash bursts of 10 sparks each (LavaSplash.cpp). */
struct clLavaSplash : clMapEffectParts {
    clNormal3D *fluidIn;
    clNormal3D *fluidOut;
    clNormal3D *drop;
    struct HSD_JObj *joints[8];
    LavaSparkBurst bursts[30];
    int randIdx;

    clLavaSplash();
    virtual ~clLavaSplash();
    virtual void Update();
    virtual void Draw();
    int Spawn(float x, float y, float z, float size);
};

#endif /* GAME_TYPES_CLLAVASPLASH_H */
