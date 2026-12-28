#ifndef GAME_TYPES_DEMOVFX_H
#define GAME_TYPES_DEMOVFX_H

#include "game/types/HSD_JObj.h"

struct clNormal3D;

/* The demo's screen-space particle layer (0x898 bytes): three model
 * layers and 60 particles placed in view space from normalized screen
 * coordinates (DemoVfx.cpp). */
struct ScreenParticle {
    unsigned char active;
    char pad01[0x3];
    float u;
    float v;
    float depth;
    int layer;
    float scale;
    float alpha;
    float phase;
    float dphase;
};

/* A screen-space particle layer: three layers of 60 particles placed from
 * screen coordinates (DemoVfx.cpp). */
struct DemoVfx {
    clNormal3D *model;
    HSD_JObj *roots[3];
    ScreenParticle parts[60];
    int spawnTimer;
    int randA;
    int randB;
    int randC;
    int randD;
    int randE;

    DemoVfx();
    ~DemoVfx();
    void Draw();
    void Update();
};

#endif /* GAME_TYPES_DEMOVFX_H */
