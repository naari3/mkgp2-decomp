#ifndef GAME_TYPES_CLCGAMEDEMOWC_H
#define GAME_TYPES_CLCGAMEDEMOWC_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct KartVisual;
struct HSD_JObj;
struct clWCBlossom;
#include <dolphin/mtx.h>

/* The WC challenge cup's opening demo (clCGameDemoWC.cpp). */
struct clCGameDemoWC : clCGameDemo {
    unsigned char first, pad5[3];
    float frame;
    clACamera *scene;
    int lightsOwner;
    clNormal3D *normal;
    KartDriver *driver;
    KartVisual *visual;
    Mtx matrix;
    HSD_JObj *joint;
    int event;
    clWCBlossom *blossom; /* the falling blossoms */
    clCGameDemoWC();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoWC();
};

#endif /* GAME_TYPES_CLCGAMEDEMOWC_H */
