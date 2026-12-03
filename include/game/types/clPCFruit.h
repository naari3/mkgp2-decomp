#ifndef GAME_TYPES_CLPCFRUIT_H
#define GAME_TYPES_CLPCFRUIT_H

#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;

/* The PC course's fruit (objview/clPCFruit.cpp). */
struct clPCFruit : clMapEffectParts {
    clNormal3D *model;
    HSD_JObj *joint;
    clPCFruit();
    virtual ~clPCFruit();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLPCFRUIT_H */
