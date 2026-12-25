#ifndef GAME_DRAWEFFECTSMOKEFX_H
#define GAME_DRAWEFFECTSMOKEFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_KartWheel_TripleChildSpawn(struct DrawEffect *);
void DrawEffect_KartWheel_TripleChildUpdate(struct DrawEffect *child, struct Vec *pos, float scale, float alpha);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void EffectVfx82_FieldItemDropPuff_Tick(struct DrawEffect *);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DrawEffect.h"
struct Mtx34;

#ifdef __cplusplus
extern "C" {
#endif

void EffectVfx4E_TextSplash_Tick(struct DrawEffect *self);
void EffectVfx7F_PulseFan_Tick(struct DrawEffect *self);
void EffectVfx88_DustHelix_Tick(struct DrawEffect *self);
void Effect_CompoundRing_PlaceChildren(struct DrawEffect *effect, void *source, float angle, float scale, float opacity);
void Effect_DustBurst4_Update(struct DrawEffect *self);
void Effect_KartAuraCompound_Update(struct DrawEffect *effect);
void Effect_KartGlow_Update(struct DrawEffect *self);
void Effect_KartWaveGlow_Update(struct DrawEffect *effect);
void Effect_SmokeCloud_DriveSubslots(struct DrawEffect *e, Vec pos, Vec dir, float alpha);
void Effect_SmokeCloud_Update(struct DrawEffect *e);
void Effect_SmokeRing3_Update(struct DrawEffect *effect);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTSMOKEFX_H */
