#ifndef GAME_TYPES_CLMAPEFFECTMR_H
#define GAME_TYPES_CLMAPEFFECTMR_H
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

struct clNormal3D;

/* The Mario cup courses' map effects: CreateMapEffect makes one for CUP_MR.
 * */
struct clMapEffectMR : clMapEffect {
    PartsList *parts;
    unsigned char done;

    virtual ~clMapEffectMR();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectMR(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTMR_H */
