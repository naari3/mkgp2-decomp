#ifndef GAME_TYPES_CLCGAMEDEMODN_H
#define GAME_TYPES_CLCGAMEDEMODN_H

#include "game/types/clCGameDemo.h"
#include <dolphin/mtx.h>
#include "game/types/clMapEffectParts.h"

struct clACamera;
struct clNormal3D;
struct KartDriver;
struct KartVisual;
struct HSD_JObj;

#include <vector>

/* The DN challenge cup's opening demo (clCGameDemoDN.cpp). */
struct clCGameDemoDN : clCGameDemo {
    unsigned char first;
    float time;
    clACamera *scene;
    int lightsOwner;
    clNormal3D *normal;
    KartDriver *driver;
    KartVisual *visual;
    Mtx matrix;
    HSD_JObj *joint;
    std::vector<clMapEffectParts *> objs; /* clDNFlash, clDNLensflare, clDNStartCamera */
    std::vector<clNormal3D *> models;
    clCGameDemoDN();
    virtual int Update();
    virtual void Draw();
    virtual ~clCGameDemoDN();
};

#endif /* GAME_TYPES_CLCGAMEDEMODN_H */
