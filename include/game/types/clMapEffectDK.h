#ifndef GAME_TYPES_CLMAPEFFECTDK_H
#define GAME_TYPES_CLMAPEFFECTDK_H

#include "game/types/HSD_JObj.h"
struct clNormal3D;
#include "game/types/PartsList.h"
#include "game/types/clMapEffect.h"

/* The Donkey Kong cup courses' map effects: CreateMapEffect makes one for
 * CUP_DK. */
struct clMapEffectDK : clMapEffect {
    PartsList *parts;
    int seDelay;      /* frames until the ambient SE 0x27 may play again */
    int volumeRand;   /* index into g_randTable64 for its delay and volume */
    int panRand;      /* index into g_randTable48 for its pan */
    unsigned char done;

    virtual ~clMapEffectDK();
    virtual void Update();
    virtual void Draw(int mask);

    clMapEffectDK(clNormal3D *root, int zones);
};

#endif /* GAME_TYPES_CLMAPEFFECTDK_H */
