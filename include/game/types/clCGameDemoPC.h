#ifndef GAME_TYPES_CLCGAMEDEMOPC_H
#define GAME_TYPES_CLCGAMEDEMOPC_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct TornadoEffect;
struct HSD_JObj;
typedef float Mtx[3][4];

/* The PC challenge cup's opening demo (ChallengeDemoTornado.cpp). */
struct clCGameDemoPC : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    clNormal3D *obj;
    DemoDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    clCGameDemoPC();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoPC();
};

#endif /* GAME_TYPES_CLCGAMEDEMOPC_H */
