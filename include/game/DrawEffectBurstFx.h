#ifndef GAME_DRAWEFFECTBURSTFX_H
#define GAME_DRAWEFFECTBURSTFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void DrawEffect_Cb_Fog_Spawner(DrawEffect *self);
void DrawEffect_Cb_IsekiFire_Init(DrawEffect *self);
void DrawEffect_Cb_Feather_Tick(DrawEffect *self);
void DrawEffect_Cb_Smoke_Spawner(DrawEffect *self);
void DrawEffect_Cb_YellowAura_Tick(DrawEffect *self);
void DrawEffect_WaterSplash_Update(DrawEffect *self);

}

#endif /* GAME_DRAWEFFECTBURSTFX_H */
