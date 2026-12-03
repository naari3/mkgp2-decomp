#ifndef GAME_TYPES_CLKPSEKIZOU_H
#define GAME_TYPES_CLKPSEKIZOU_H

#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;

/* Bowser's Castle statue (clKPSekizou.cpp). */
struct clKPSekizou : clMapEffectParts {
    clNormal3D *model;

    clKPSekizou(HSD_JObj *at);
    virtual ~clKPSekizou();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLKPSEKIZOU_H */
