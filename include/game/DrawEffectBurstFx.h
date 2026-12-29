#ifndef GAME_DRAWEFFECTBURSTFX_H
#define GAME_DRAWEFFECTBURSTFX_H

struct DrawEffect;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void Effect_FogSpawner_Update(DrawEffect *self);
void Effect_IsekiFire_Init(DrawEffect *self);
void Effect_Feather_Update(DrawEffect *self);
void Effect_SmokeSpawner_Update(DrawEffect *self);
void Effect_YellowAura_Update(DrawEffect *self);
void Effect_WaterSplash_Update(DrawEffect *self);

}

#endif /* GAME_DRAWEFFECTBURSTFX_H */
