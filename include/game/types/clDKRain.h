#ifndef GAME_TYPES_CLDKRAIN_H
#define GAME_TYPES_CLDKRAIN_H
#include "game/types/clMapEffectParts.h"
struct RainScreen;
struct ZoneVolume;
class clNormal3D;
struct clDKRain : clMapEffectParts {
    RainScreen *model;
    ZoneVolume *zone;
    unsigned char hit;
    unsigned char align[3];
    clNormal3D *archive;
    float alpha;
    clDKRain();
    virtual ~clDKRain();
    virtual void Update();
    virtual void Draw();
};
#endif
