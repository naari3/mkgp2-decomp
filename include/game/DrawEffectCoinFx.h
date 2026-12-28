#ifndef GAME_DRAWEFFECTCOINFX_H
#define GAME_DRAWEFFECTCOINFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

extern "C" {

struct DrawEffect;
void CoinJumpFx_SpawnSlots(DrawEffect *);
void CoinJumpFx_UpdateParticleGrid(DrawEffect *fx, Vec pos, float scale, float alpha);
void Effect_BindRes25_Init(DrawEffect *); /* the definition's own type */
void Effect_BindRes25_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_DustScatter_Update(DrawEffect *);
void Effect_TwoChild_Res3C_3D_FollowItem(DrawEffect *fx, Vec pos, float size, float alpha);
void Effect_TwoChild_Res3C_3D_Init(DrawEffect *);

}

#include "game/types/DrawEffect.h"

extern "C" {

void Effect_TwoChild_Res35_36_FollowItem(DrawEffect *effect, float matrix[4][4], float alpha);
void Effect_BindRes31or34_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_BindRes31or34_Init(DrawEffect *effect);
void Effect_BossGaraga_FollowItem(DrawEffect *effect, float matrix[4][4], float phase);
void Effect_FourSpark_Res65_68_Update(DrawEffect *effect);
void Effect_KartTrailRes3A_Update(DrawEffect *effect);
void Effect_BossGaraga_Update(DrawEffect *effect);
void Effect_SparkSprayCompound_Init(DrawEffect *effect);
void Effect_SpinBurst_Update(DrawEffect *effect);
void Effect_SparkSprayCompound_FollowItem(DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_TwoChild_Res35_36_Init(DrawEffect *effect);

}

#endif /* GAME_DRAWEFFECTCOINFX_H */
