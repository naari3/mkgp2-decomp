#ifndef GAME_TYPES_CLRBSHOOTINGSTAR_H
#define GAME_TYPES_CLRBSHOOTINGSTAR_H

#include "game/types/clMapEffectParts.h"

struct clNormal3D;
struct ViewMatrixParticle;
struct ViewBillboardParticle;

/* The RB course's shooting stars (objview/clRBShootingStar.cpp). */
class clRBShootingStar : public clMapEffectParts {
public:
    virtual ~clRBShootingStar();
    virtual void Update();
    virtual void Draw();
    clRBShootingStar(clNormal3D *);
    clNormal3D *model, *billboard;
    int count;
    ViewMatrixParticle *matrices;
    ViewBillboardParticle *particles;
    int delay, randomIndex, variationIndex;
};

#endif /* GAME_TYPES_CLRBSHOOTINGSTAR_H */
