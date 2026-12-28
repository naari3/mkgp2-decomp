#ifndef GAME_TYPES_CLCGAMEDEMOYI_H
#define GAME_TYPES_CLCGAMEDEMOYI_H

#include "game/types/clCGameDemo.h"
#include "game/types/SpawnRow.h"

struct clACamera;
struct clNormal3D;
struct CollisionFile;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
#include "game/types/MtxTypes.h"

/* The YI challenge cup's opening demo (clCGameDemoYI.cpp). */
struct clCGameDemoYI : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    CollisionFile *collision;
    KartDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    SpawnRow coins[51]; /* 50 joints of the model and the end row */
    clCGameDemoYI();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoYI();
};

#endif /* GAME_TYPES_CLCGAMEDEMOYI_H */
