#ifndef GAME_TYPES_CLCGAMEDEMODK_H
#define GAME_TYPES_CLCGAMEDEMODK_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct TornadoEffect;
struct HSD_JObj;
typedef float Mtx[3][4];

/* The DK challenge cup's opening demo (ChallengeDemoShell.cpp). */
struct clCGameDemoDK : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    clNormal3D *shells;
    DemoDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoDK();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDK();
};

#endif /* GAME_TYPES_CLCGAMEDEMODK_H */
