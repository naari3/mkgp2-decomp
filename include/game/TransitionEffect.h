#ifndef GAME_TRANSITIONEFFECT_H
#define GAME_TRANSITIONEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CameraEffect_Apply(void *, float, int);
int ShadowBillboard_SetEffectParams(void *, int, float, float, float, float);
void TransitionEffect_GetOrCreate(void);
void TransitionEffect_RenderPass(void *te, int pass);
void TransitionEffect_Tick(void *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TRANSITIONEFFECT_H */
