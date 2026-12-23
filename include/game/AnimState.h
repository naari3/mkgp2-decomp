#ifndef GAME_ANIMSTATE_H
#define GAME_ANIMSTATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *AnimStatePool_Alloc(void *pool);
void AnimStatePool_Free(void *anim);
float AnimState_GetTotalScaleX(void *anim);
float AnimState_GetTotalScaleY(void *anim);
float AnimState_GetTotalScaleZ(void *anim);
void AnimState_SetGlobalScale(void *anim, float scale);
void AnimState_Step(void *anim);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ANIMSTATE_H */
