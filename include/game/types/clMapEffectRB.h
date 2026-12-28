#ifndef GAME_TYPES_CLMAPEFFECTRB_H
#define GAME_TYPES_CLMAPEFFECTRB_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
#include "game/types/PartsCtx.h"
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

/* The Rainbow cup courses' map effects: CreateMapEffect makes one for CUP_RB
 * and CUP_RB_CHALLENGE. */
struct clMapEffectRB : clMapEffect {
    PartsList *parts;
    PartsCtx *ctx;
    unsigned char done;

    virtual ~clMapEffectRB();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectRB(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTRB_H */
