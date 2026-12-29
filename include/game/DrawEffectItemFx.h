#ifndef GAME_DRAWEFFECTITEMFX_H
#define GAME_DRAWEFFECTITEMFX_H

#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

struct DrawEffect;
extern "C" {

void Effect_KillerFire_Init(DrawEffect *);
void Effect_TipSparkPair_Update(DrawEffect *);
void Effect_KlaxonNote_Update(DrawEffect *self);
void Effect_OnchiSoundWave_Update(DrawEffect *self);
void Effect_KillerFire_FollowItem(DrawEffect *self, float (*matrix)[4]);

void Effect_BombRing_Update(DrawEffect *);

void Effect_DossunPressSpawner_Update(DrawEffect *self);
void Effect_ItemSmokeSwarm_Update(DrawEffect *self);
void Effect_DengekiStickGlow_Init(DrawEffect *self);
void Effect_FlameTip_Init(DrawEffect *self);
void Effect_RallyXSmokeSpawner4Wheel_Update(DrawEffect *self);
void Effect_FlameTip_FollowItem(DrawEffect *self, float (*mtx)[4]);
void Effect_DengekiStickGlow_FollowItem(DrawEffect *self, float (*mtx)[4], float alpha);
void Effect_TipSparkBurst_Update(DrawEffect *self);
void Effect_ExplosionCompound_Update(DrawEffect *self);
void Effect_Kansyakudama_Update(DrawEffect *self);
void Effect_BazookaBlast_Update(DrawEffect *self);
void Effect_ThunderUp_Init(DrawEffect *self);
void Effect_RainOrSnow_Init(DrawEffect *self);

}

#endif /* GAME_DRAWEFFECTITEMFX_H */
