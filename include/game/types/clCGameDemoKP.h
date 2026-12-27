#ifndef GAME_TYPES_CLCGAMEDEMOKP_H
#define GAME_TYPES_CLCGAMEDEMOKP_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
struct DemoVfx;
#include "game/types/MtxTypes.h"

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
    KartDriver *driver;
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
