#ifndef GAME_ANIMSTATE_H
#define GAME_ANIMSTATE_H

/* The animation-state functions (AnimState.cpp), as defined there. */

struct AnimState;

extern "C" {

AnimState *AnimStatePool_Alloc(struct AnimEntry *entries);
void AnimStatePool_Free(void *state);
void AnimStatePool_FreeAll();
void AnimStatePool_ZeroInit();

}

#include "game/types/AnimState.h"

#endif /* GAME_ANIMSTATE_H */
