#ifndef GAME_TYPES_CLCGAMEDEMOKP_H
#define GAME_TYPES_CLCGAMEDEMOKP_H

#include "game/types/clCGameDemo.h"
#include <dolphin/mtx.h>

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct KartVisual;
struct HSD_JObj;
struct DemoVfx;

/* The KP challenge cup's opening demo (clCGameDemoKP.cpp). */
struct clCGameDemoKP : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int lightsOwner;
    clNormal3D *map;
    clNormal3D *boss;
    clNormal3D *effect;
    HSD_JObj *bossJoint;
    HSD_JObj *effectJoints[5];
    KartDriver *driver;
    KartVisual *visual;
    Mtx matrix;
    HSD_JObj *playerJoint;
    DemoVfx *vfx;
    HSD_JObj *sceneJoints[5]; /* the three lava flows (texture scroll), the sky dome and the clouds */
    float skyDomeYaw;
    float skyCloudYaw;
    clCGameDemoKP();
    void CreateBoss();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoKP();
};

#endif /* GAME_TYPES_CLCGAMEDEMOKP_H */
