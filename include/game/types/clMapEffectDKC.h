#ifndef GAME_TYPES_CLMAPEFFECTDKC_H
#define GAME_TYPES_CLMAPEFFECTDKC_H

#include "game/types/clMapEffect.h"
#include "game/SceneFog.h"

/* The Donkey Kong cup challenge course's map effects (CreateMapEffect for
 * CUP_DK_CHALLENGE). */
struct clMapEffectDKC : clMapEffect {
    int wait;
    int volIdx;
    int panIdx;
    unsigned char done;

    virtual ~clMapEffectDKC();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectDKC() {
        wait = 0;
        volIdx = 0;
        panIdx = 0;
        done = 0;
        SceneFog_Create(0);
        SceneFog_SetType(2);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(10000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
    }
};

#endif /* GAME_TYPES_CLMAPEFFECTDKC_H */
