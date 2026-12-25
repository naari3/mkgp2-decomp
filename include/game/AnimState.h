#ifndef GAME_ANIMSTATE_H
#define GAME_ANIMSTATE_H

/* The animation-state functions (AnimState.c), as defined there. */

struct AnimState;

#ifdef __cplusplus
extern "C" {
#endif

void *AnimStatePool_Alloc(void *data);
void AnimStatePool_Free(void *state);
void AnimStatePool_FreeAll(void);
void AnimStatePool_ZeroInit(void);
float AnimState_GetTotalWeight(struct AnimState *self);
float AnimState_GetTotalScaleX(struct AnimState *self);
float AnimState_GetTotalScaleY(struct AnimState *self);
float AnimState_GetTotalScaleZ(struct AnimState *self);
void AnimState_SetGlobalScale(struct AnimState *self, float scale);
void AnimState_SetEnabledTimers(struct AnimState *self, float t);
int AnimState_Step(struct AnimState *s);
void AnimState_Reset(struct AnimState *self, void *entries);
struct AnimState *AnimState_New(struct AnimState *self, void *entries);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ANIMSTATE_H */
