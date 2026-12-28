#ifndef GAME_TYPES_CLMAPEFFECTKPC_H
#define GAME_TYPES_CLMAPEFFECTKPC_H

#include "game/types/clMapEffect.h"

/* The Bowser cup challenge course's map effects (CreateMapEffect for
 * CUP_KP_CHALLENGE). */
struct clMapEffectKPC : clMapEffect {
    unsigned char done;

    virtual ~clMapEffectKPC();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectKPC() {
        done = 0;
    }
};

#endif /* GAME_TYPES_CLMAPEFFECTKPC_H */
