#ifndef GAME_TYPES_CLDKOSTRICH_H
#define GAME_TYPES_CLDKOSTRICH_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct ZoneVolume;
struct Ostrich;

/* The DK course's ostriches (mapeffect/clDKOstrich.cpp). */
class clDKOstrich : public clMapEffectParts {
public:
    clNormal3D *model;
    ZoneVolume *zone;
    Ostrich *birds;

    clDKOstrich();
    virtual ~clDKOstrich();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLDKOSTRICH_H */
