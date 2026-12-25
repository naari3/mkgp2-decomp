#ifndef GAME_DRAWEFFECTBURSTFX_H
#define GAME_DRAWEFFECTBURSTFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_Cb_KartFlatBurst_Spawner(struct DrawEffect *self);
void DrawEffect_Cb_KartHaloPlate_Init(struct DrawEffect *self);
void DrawEffect_Cb_KartRotatingSparkle_Tick(struct DrawEffect *self);
void DrawEffect_Cb_KartSparkleSpray_Spawner(struct DrawEffect *self);
void DrawEffect_Cb_KartTwoPlaneRing_Tick(struct DrawEffect *self);
void DrawEffect_Splatter_Update(struct DrawEffect *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTBURSTFX_H */
