#ifndef GAME_TYPES_CLMAPEFFECTYI_H
#define GAME_TYPES_CLMAPEFFECTYI_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
#include "game/types/PartsList.h"
#include "game/types/YIState.h"
#include "game/types/clMapEffect.h"

/* The Yoshi cup courses' map effects: CreateMapEffect makes one for CUP_YI
 * and CUP_YI_CHALLENGE. */
struct clMapEffectYI : clMapEffect {
    PartsList *parts;
    YIState *state;

    virtual ~clMapEffectYI();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectYI(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTYI_H */
