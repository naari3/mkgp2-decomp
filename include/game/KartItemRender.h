#ifndef GAME_KARTITEMRENDER_H
#define GAME_KARTITEMRENDER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TornadoEffect;

#ifdef __cplusplus
extern "C" {
#endif

void KartItem_DispatchEffectRenderByState(struct TornadoEffect *item);
void KartItem_FlushPendingRender(struct TornadoEffect *item);
void KartItem_EndRenderOverride(struct TornadoEffect *item);
void KartItem_FlushRenderIfReady(struct TornadoEffect *item);
void VisualEffectHolder_Dtor(void *, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTITEMRENDER_H */
