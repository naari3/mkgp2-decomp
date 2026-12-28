#ifndef GAME_TYPES_CLMAPEFFECTWC_H
#define GAME_TYPES_CLMAPEFFECTWC_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

/* The Wario cup courses' map effects: CreateMapEffect makes one for CUP_WC.
 * */
struct clMapEffectWC : clMapEffect {
    PartsList *parts;
    unsigned char done;

    virtual ~clMapEffectWC();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectWC(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTWC_H */
