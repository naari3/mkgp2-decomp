#ifndef GAME_TYPES_CLCGAMEDEMODK_H
#define GAME_TYPES_CLCGAMEDEMODK_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct KartVisual;
struct HSD_JObj;
#include <dolphin/mtx.h>

/* The DK challenge cup's opening demo (clCGameDemoDK.cpp). */
struct clCGameDemoDK : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int lightsOwner;
    clNormal3D *normal;
    clNormal3D *shells;
    KartDriver *driver;
    KartVisual *visual;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoDK();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDK();
};

#endif /* GAME_TYPES_CLCGAMEDEMODK_H */
