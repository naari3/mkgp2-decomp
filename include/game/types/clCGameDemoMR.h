#ifndef GAME_TYPES_CLCGAMEDEMOMR_H
#define GAME_TYPES_CLCGAMEDEMOMR_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct KartVisual;
struct HSD_JObj;
#include <dolphin/mtx.h>

/* The MR challenge cup's opening demo (clCGameDemoMR.cpp). */

struct clCGameDemoMR : clCGameDemo {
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
    clCGameDemoMR();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoMR();
};

#endif /* GAME_TYPES_CLCGAMEDEMOMR_H */
