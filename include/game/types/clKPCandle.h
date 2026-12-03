#ifndef GAME_TYPES_CLKPCANDLE_H
#define GAME_TYPES_CLKPCANDLE_H

#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;

/* Bowser's Castle candle (clKPCandle.cpp). */
struct clKPCandle : clMapEffectParts {
    virtual ~clKPCandle();
    virtual void Update();
    virtual void Draw();
    clNormal3D *model;
    HSD_JObj *chain;
    clKPCandle(HSD_JObj *src);
};

#endif /* GAME_TYPES_CLKPCANDLE_H */
