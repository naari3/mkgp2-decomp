#ifndef GAME_DRAWEFFECTITEMFX_H
#define GAME_DRAWEFFECTITEMFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

struct DrawEffect;
extern "C" {

void Effect_KillerFire_Init(DrawEffect *);
void Effect_TipSparkPair_Update(DrawEffect *);
void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(DrawEffect *self);
void DrawEffect_Cb_UVScroll_Tick(DrawEffect *self);
void Effect_KillerFire_FollowItem(DrawEffect *self, float (*matrix)[4]);
void Effect_TipSparkPair_FollowItem(DrawEffect *self, Vec position, float scale, float alpha);

void Effect_BombRing_Update(DrawEffect *);

}

#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"

extern "C" {

void DrawEffect_Cb_ItemBoxBurstSpawner(DrawEffect *self);
void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(DrawEffect *self);
void DrawEffect_Cb_DengekiStickGlow_Init(DrawEffect *self);
void DrawEffect_Cb_ImpactRingSource_Init(DrawEffect *self);
void DrawEffect_Cb_RalySmokeSpawner_4Wheel(DrawEffect *self);
void DrawEffect_UVScroll_FollowItem(DrawEffect *self, Vec origin, float speed, float alpha);
void DrawEffect_ImpactRingSource_FollowItem(DrawEffect *self, float (*mtx)[4]);
void DrawEffect_DengekiStickGlow_FollowItem(DrawEffect *self, float (*mtx)[4], float alpha);
void Effect_TipSparkBurst_Update(DrawEffect *effect);
void Effect_Explosion_Compound_Update(DrawEffect *effect);
void Effect_Kansyakudama_Update(DrawEffect *effect);
void Effect_KartJoint12_3Stage_Update(DrawEffect *effect);
void Effect_ThunderUp_Init(DrawEffect *effect);
void Effect_RainOrSnow_Init(DrawEffect *effect);
void Effect_ThunderUp_FollowItem(DrawEffect *self, Vec pos, float scale, float alpha);
void Effect_RainOrSnow_FollowItem(DrawEffect *self, Vec position, float scale, float alpha);

}

#endif /* GAME_DRAWEFFECTITEMFX_H */
