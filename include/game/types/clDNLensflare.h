#ifndef GAME_TYPES_CLDNLENSFLARE_H
#define GAME_TYPES_CLDNLENSFLARE_H

#include "game/types/clMapEffectParts.h"

struct clLensFlare;

/* Waluigi Stadium's lens flares (DNLensflare.cpp). */
struct clDNLensflare : clMapEffectParts {
    clLensFlare *flares[4];

    clDNLensflare();
    virtual ~clDNLensflare();
    virtual void Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLDNLENSFLARE_H */
