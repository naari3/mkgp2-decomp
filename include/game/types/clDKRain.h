#ifndef GAME_TYPES_CLDKRAIN_H
#define GAME_TYPES_CLDKRAIN_H
#include "game/types/clMapEffectParts.h"
struct RainScreen;
struct ZoneVolume;
class clNormal3D;
/* The rain on the DK course (mapeffect/clDKRain.cpp). */
struct clDKRain : clMapEffectParts {
    RainScreen *screen;     /* the rain streaks over the camera */
    ZoneVolume *zone;
    unsigned char inZone;   /* the camera is inside one of the rain zones */
    unsigned char align[3];
    clNormal3D *jungleRain; /* DK_jungle_rain.dat, the long round only */
    float alpha;
    clDKRain();
    virtual ~clDKRain();
    virtual void Update();
    virtual void Draw();
};
#endif
