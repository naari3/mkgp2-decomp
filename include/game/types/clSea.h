#ifndef GAME_TYPES_CLSEA_H
#define GAME_TYPES_CLSEA_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct WaveTex;

/* The animated sea surface (objview/clSea.cpp). */
class clSea : public clMapEffectParts {
public:
    clNormal3D *model;
    WaveTex *wave;

    clSea();
    virtual ~clSea();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLSEA_H */
