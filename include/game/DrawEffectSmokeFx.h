#ifndef GAME_DRAWEFFECTSMOKEFX_H
#define GAME_DRAWEFFECTSMOKEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

extern "C" {

void DrawEffect_KartWheel_TripleChildSpawn(DrawEffect *);
void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *child, Vec pos, float scale, float alpha);

void EffectVfx82_FieldItemDropPuff_Tick(DrawEffect *);

}

#include "game/types/DrawEffect.h"
struct Mtx34;

extern "C" {

void EffectVfx4E_TextSplash_Tick(DrawEffect *self);
void EffectVfx7F_PulseFan_Tick(DrawEffect *self);
void EffectVfx88_DustHelix_Tick(DrawEffect *self);
void Effect_CompoundRing_PlaceChildren(DrawEffect *effect, float (*source)[4], float angle, float scale, float opacity);
void Effect_DustBurst4_Update(DrawEffect *self);
void Effect_KartAuraCompound_Update(DrawEffect *effect);
void Effect_KartGlow_Update(DrawEffect *self);
void Effect_KartWaveGlow_Update(DrawEffect *effect);
void Effect_SmokeCloud_DriveSubslots(DrawEffect *e, Vec pos, Vec dir, float alpha);
void Effect_SmokeCloud_Update(DrawEffect *e);
void Effect_SmokeRing3_Update(DrawEffect *effect);

}

#endif /* GAME_DRAWEFFECTSMOKEFX_H */
