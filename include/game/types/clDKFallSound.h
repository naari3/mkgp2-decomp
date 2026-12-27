#ifndef GAME_TYPES_CLDKFALLSOUND_H
#define GAME_TYPES_CLDKFALLSOUND_H

#include "game/types/clMapEffectParts.h"

#include "game/types/Vec.h"
struct HSD_JObj;

/* The DK course's waterfall sound sources (clDKFallSound.cpp). */
struct clDKFallSound : clMapEffectParts {
    Vec *positions;
    int count;
    unsigned char playing;
    virtual ~clDKFallSound();
    virtual void Update();
    clDKFallSound(HSD_JObj *root);
};

#endif /* GAME_TYPES_CLDKFALLSOUND_H */
