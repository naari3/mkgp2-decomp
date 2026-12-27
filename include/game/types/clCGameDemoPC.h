#ifndef GAME_TYPES_CLCGAMEDEMOPC_H
#define GAME_TYPES_CLCGAMEDEMOPC_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
#include "game/types/MtxTypes.h"

/* The PC challenge cup's opening demo (clCGameDemoPC.cpp). */
struct clCGameDemoPC : clCGameDemo {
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
    clCGameDemoPC();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoPC();
};

#endif /* GAME_TYPES_CLCGAMEDEMOPC_H */
