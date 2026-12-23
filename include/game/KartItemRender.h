#ifndef GAME_KARTITEMRENDER_H
#define GAME_KARTITEMRENDER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void KartItem_DispatchEffectRenderByState(void *);
void KartItem_FlushPendingRender(void *);
void KartItem_FlushPendingRender_v2(void *);
void KartItem_FlushRenderIfReady(void *);
void VisualEffectHolder_Dtor(void *, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTITEMRENDER_H */
