#ifndef GAME_TYPES_CLCGAMEDEMOYI_H
#define GAME_TYPES_CLCGAMEDEMOYI_H

#include "game/types/clCGameDemo.h"
#include "game/types/CoinSpawn.h"

struct clACamera;
struct clNormal3D;
struct CollisionFile;
struct KartDriver;
struct TornadoEffect;
struct HSD_JObj;
#include "game/types/MtxTypes.h"

/* The demo's coin table, handed to CoinSystem_Init. */
struct DemoCoinSet {
    CoinSpawn entries[50];
    char pad320[0x32C - 0x320];
    int mode;
};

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
    DemoCoinSet coins;
    clCGameDemoYI();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoYI();
};

#endif /* GAME_TYPES_CLCGAMEDEMOYI_H */
