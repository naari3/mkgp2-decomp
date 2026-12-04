#ifndef GAME_TYPES_CLCGAMEDEMOMR_H
#define GAME_TYPES_CLCGAMEDEMOMR_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct TornadoEffect;
struct HSD_JObj;
typedef float Mtx[3][4];

/* The MR challenge cup's opening demo (ChallengeDemoObj.cpp). */

struct clCGameDemoMR : clCGameDemo {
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
    clCGameDemoMR();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoMR();
};

#endif /* GAME_TYPES_CLCGAMEDEMOMR_H */
