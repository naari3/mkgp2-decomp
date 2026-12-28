#ifndef GAME_TYPES_CLMAPEFFECTWCC_H
#define GAME_TYPES_CLMAPEFFECTWCC_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

/* The Wario cup challenge course's map effects (CreateMapEffect for
 * CUP_WC_CHALLENGE). */
struct clMapEffectWCC : clMapEffect {
    PartsList *parts;
    unsigned char done;

    virtual ~clMapEffectWCC();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectWCC(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTWCC_H */
