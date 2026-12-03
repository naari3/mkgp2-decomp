#ifndef GAME_TYPES_CLKPCHARA_H
#define GAME_TYPES_CLKPCHARA_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
class clKPCharaData;

/* The KP course's characters (mapeffect/clKPChara.cpp). */
class clKPChara : public clMapEffectParts {
public:
    clNormal3D *models[3];
    clKPCharaData *nodes;

    clKPChara();
    virtual ~clKPChara();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLKPCHARA_H */
