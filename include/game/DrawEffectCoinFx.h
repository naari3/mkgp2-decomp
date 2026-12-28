#ifndef GAME_DRAWEFFECTCOINFX_H
#define GAME_DRAWEFFECTCOINFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

extern "C" {

struct DrawEffect;
void CoinJumpFx_SpawnSlots(struct DrawEffect *);
void CoinJumpFx_UpdateParticleGrid(struct DrawEffect *fx, Vec pos, float scale, float alpha);
void Effect_BindRes25_Init(struct DrawEffect *); /* the definition's own type */
void Effect_BindRes25_FollowItem(struct DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_DustScatter_Update(struct DrawEffect *);
void Effect_TwoChild_Res3C_3D_FollowItem(struct DrawEffect *fx, Vec pos, float size, float alpha);
void Effect_TwoChild_Res3C_3D_Init(struct DrawEffect *);

}

#include "game/types/DrawEffect.h"

extern "C" {

void Effect_TwoChild_Res35_36_FollowItem(struct DrawEffect *effect, float matrix[4][4], float alpha);
void Effect_BindRes31or34_FollowItem(struct DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_BindRes31or34_Init(struct DrawEffect *effect);
void Effect_BindRes5Aor5B_AnimSpeed(struct DrawEffect *effect, float matrix[4][4], float phase);
void Effect_FourSpark_Res65_68_Update(struct DrawEffect *effect);
void Effect_KartTrailRes3A_Update(struct DrawEffect *effect);
void Effect_SeC2_PositionalUpdate(struct DrawEffect *effect);
void Effect_SparkSprayCompound_Init(struct DrawEffect *effect);
void Effect_SpinBurst_Update(struct DrawEffect *effect);
void Effect_SparkSprayCompound_FollowItem(struct DrawEffect *effect, Vec position, float scale, float alpha);
void Effect_TwoChild_Res35_36_Init(struct DrawEffect *effect);

}

#endif /* GAME_DRAWEFFECTCOINFX_H */
