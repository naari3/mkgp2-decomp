#ifndef GAME_TYPES_CLCGAMEDEMOMR_H
#define GAME_TYPES_CLCGAMEDEMOMR_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
#include "game/types/MtxTypes.h"

/* The MR challenge cup's opening demo (clCGameDemoMR.cpp). */

struct clCGameDemoMR : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    clNormal3D *obj;
    KartDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoMR();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoMR();
};

#endif /* GAME_TYPES_CLCGAMEDEMOMR_H */
