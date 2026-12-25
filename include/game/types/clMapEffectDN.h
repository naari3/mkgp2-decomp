#ifndef GAME_TYPES_CLMAPEFFECTDN_H
#define GAME_TYPES_CLMAPEFFECTDN_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

struct clMapEffectDN : clMapEffect {
    PartsList *parts;
    unsigned char done;

    virtual ~clMapEffectDN();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectDN(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTDN_H */
