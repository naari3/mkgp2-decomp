#ifndef GAME_TYPES_HANDLEF_H
#define GAME_TYPES_HANDLEF_H

#include "game/types/Handle.h"

/* clCSPartsChallenge's view of clMnPedalSprTask (types/clMnPedalTasks.h):
 * Stop is its Finish slot, x and y are at 0x1C. The real header needs
 * <memory> (FlowScene.h), which the result-part units cannot include. */
struct HandleF : Handle {
    unsigned char pad[0x18];
    float x, y;
    void SetXY(float a, float b) {
        x = a;
        y = b;
    }
};

#endif /* GAME_TYPES_HANDLEF_H */
