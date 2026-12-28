#ifndef GAME_TYPES_DEMOVFX_H
#define GAME_TYPES_DEMOVFX_H

#include "game/types/HSD_JObj.h"

struct clNormal3D;

/* One ember: its normalized screen position, view-space depth, which of
 * the three model layers it uses, its scale and alpha, and the phase (and
 * its per-frame step) that sways it and pulses its alpha. */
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

/* The embers in front of the camera in the Bowser castle race (0x898
 * bytes, DemoVfx.cpp). */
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
