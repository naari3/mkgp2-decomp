#ifndef GAME_TYPES_CLCGAMEDEMODK_H
#define GAME_TYPES_CLCGAMEDEMODK_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
#include "game/types/MtxTypes.h"

/* The DK challenge cup's opening demo (clCGameDemoDK.cpp). */
struct clCGameDemoDK : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    clNormal3D *shells;
    KartDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoDK();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDK();
};

#endif /* GAME_TYPES_CLCGAMEDEMODK_H */
