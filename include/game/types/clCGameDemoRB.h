#ifndef GAME_TYPES_CLCGAMEDEMORB_H
#define GAME_TYPES_CLCGAMEDEMORB_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
#include "game/types/MtxTypes.h"

/* The RB challenge cup's opening demo (clCGameDemoRB.cpp). */
struct clCGameDemoRB : clCGameDemo {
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
    clCGameDemoRB();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoRB();
};

#endif /* GAME_TYPES_CLCGAMEDEMORB_H */
