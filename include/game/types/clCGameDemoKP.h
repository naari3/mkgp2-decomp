#ifndef GAME_TYPES_CLCGAMEDEMOKP_H
#define GAME_TYPES_CLCGAMEDEMOKP_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct TornadoEffect;
struct HSD_JObj;
struct DemoVfx;
typedef float Mtx[3][4];

/* The KP challenge cup's opening demo (clCGameDemoKP.cpp). */
struct clCGameDemoKP : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    clNormal3D *extra;
    clNormal3D *effect;
    HSD_JObj *joint;
    HSD_JObj *effectJoints[5];
    DemoDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *anchor;
    DemoVfx *vfx;
    HSD_JObj *bones[5];
    float boneFrame;
    float boneSpeed;
    clCGameDemoKP();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoKP();
};

#endif /* GAME_TYPES_CLCGAMEDEMOKP_H */
