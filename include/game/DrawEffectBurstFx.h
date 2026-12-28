#ifndef GAME_DRAWEFFECTBURSTFX_H
#define GAME_DRAWEFFECTBURSTFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void DrawEffect_Cb_KartFlatBurst_Spawner(DrawEffect *self);
void DrawEffect_Cb_KartHaloPlate_Init(DrawEffect *self);
void DrawEffect_Cb_KartRotatingSparkle_Tick(DrawEffect *self);
void DrawEffect_Cb_KartSparkleSpray_Spawner(DrawEffect *self);
void DrawEffect_Cb_KartTwoPlaneRing_Tick(DrawEffect *self);
void DrawEffect_Splatter_Update(DrawEffect *self);

}

#endif /* GAME_DRAWEFFECTBURSTFX_H */
