#ifndef GAME_ANIMSTATE_H
#define GAME_ANIMSTATE_H

/* The animation-state functions (AnimState.cpp), as defined there. */

struct AnimState;

#ifdef __cplusplus
extern "C" {
#endif

void *AnimStatePool_Alloc(void *data);
void AnimStatePool_Free(void *state);
void AnimStatePool_FreeAll(void);
void AnimStatePool_ZeroInit(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/AnimState.h"
extern "C" {
#endif
/* Methods of AnimState (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
float AnimState_GetTotalWeight(struct AnimState *self);
float AnimState_GetTotalScaleX(struct AnimState *self);
float AnimState_GetTotalScaleY(struct AnimState *self);
float AnimState_GetTotalScaleZ(struct AnimState *self);
void AnimState_SetGlobalScale(struct AnimState *self, float scale);
void AnimState_SetEnabledTimers(struct AnimState *self, float t);
int AnimState_Step(struct AnimState *s);
void AnimState_Reset(struct AnimState *self, void *entries);
#ifdef __cplusplus
}
#endif

#endif /* GAME_ANIMSTATE_H */
