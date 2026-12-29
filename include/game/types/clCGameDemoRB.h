#ifndef GAME_TYPES_CLCGAMEDEMORB_H
#define GAME_TYPES_CLCGAMEDEMORB_H

#include "game/types/clCGameDemo.h"
#include <dolphin/mtx.h>

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct KartVisual;
struct HSD_JObj;

/* The RB challenge cup's opening demo (clCGameDemoRB.cpp). */
struct clCGameDemoRB : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int lightsOwner;
    clNormal3D *normal;
    clNormal3D *obj;
    KartDriver *driver;
    KartVisual *visual;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoRB();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoRB();
};

#endif /* GAME_TYPES_CLCGAMEDEMORB_H */
