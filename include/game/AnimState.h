#ifndef GAME_ANIMSTATE_H
#define GAME_ANIMSTATE_H

/* The animation-state functions (AnimState.cpp), as defined there. */

struct AnimState;

extern "C" {

struct AnimState *AnimStatePool_Alloc(void *data);
void AnimStatePool_Free(void *state);
void AnimStatePool_FreeAll(void);
void AnimStatePool_ZeroInit(void);

}

#include "game/types/AnimState.h"

#endif /* GAME_ANIMSTATE_H */
