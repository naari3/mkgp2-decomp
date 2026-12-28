#ifndef GAME_DRAWEFFECTITEMFX_H
#define GAME_DRAWEFFECTITEMFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

struct DrawEffect;
extern "C" {

void Effect_Res76_MatrixSource_Init(DrawEffect *);
void Effect_TwoChild_Res8F_Update(DrawEffect *);
void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(DrawEffect *self);
void DrawEffect_Cb_UVScroll_Tick(DrawEffect *self);
void Effect_Res76_MatrixSource_FollowItem(DrawEffect *self, float (*matrix)[4]);
void Effect_TwoChild_Res8F_FollowItem(DrawEffect *self, Vec position, float scale, float alpha);

void Effect_KartJoint15_Res7B_Update(DrawEffect *);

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
void Effect_Burst_Res8F_Update(DrawEffect *effect);
void Effect_Explosion_Compound_Update(DrawEffect *effect);
void Effect_KartAttach_Res59_Update(DrawEffect *effect);
void Effect_KartJoint12_3Stage_Update(DrawEffect *effect);
void Effect_Res5F_Init(DrawEffect *effect);
void Effect_Res7Eor62_Variant_Init(DrawEffect *effect);
void Effect_Res5F_FollowItem(DrawEffect *self, Vec pos, float scale, float alpha);
void Effect_Res7Eor62_Variant_FollowItem(DrawEffect *self, Vec position, float scale, float alpha);

}

#endif /* GAME_DRAWEFFECTITEMFX_H */
