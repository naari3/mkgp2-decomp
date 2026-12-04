#ifndef GAME_TYPES_CLCGAMEDEMORB_H
#define GAME_TYPES_CLCGAMEDEMORB_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct TornadoEffect;
struct HSD_JObj;
typedef float Mtx[3][4];

/* The RB challenge cup's opening demo (ChallengeDemoUra.cpp). */
struct clCGameDemoRB : clCGameDemo {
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
    clCGameDemoRB();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoRB();
};

#endif /* GAME_TYPES_CLCGAMEDEMORB_H */
