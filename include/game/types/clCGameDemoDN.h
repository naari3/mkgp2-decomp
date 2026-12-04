#ifndef GAME_TYPES_CLCGAMEDEMODN_H
#define GAME_TYPES_CLCGAMEDEMODN_H

#include "game/types/clCGameDemo.h"

struct clACamera;
struct clNormal3D;
struct DemoDriver;
struct TornadoEffect;
struct HSD_JObj;
typedef float Mtx[3][4];


#include "game/types/PtrVec.h"

/* The stadium effects the demo runs (sizes only; defined in clDNFlash.cpp,
 * clDNLensflare.cpp, clDNStartCamera.cpp). Their base is clMapEffectParts,
 * seen here without its inline destructor so the unit emits no copy. */
struct DemoObj {
    virtual ~DemoObj();
    virtual void Update();
    virtual void Draw();
};

/* The DN challenge cup's opening demo (clCGameDemoDN.cpp). */
struct clCGameDemoDN : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int drawHandle;
    clNormal3D *normal;
    DemoDriver *driver;
    TornadoEffect *tornado;
    Mtx matrix;
    HSD_JObj *joint;
    PtrVec<DemoObj *> objs;
    PtrVec<clNormal3D *> models;
    clCGameDemoDN();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDN();
};

#endif /* GAME_TYPES_CLCGAMEDEMODN_H */
