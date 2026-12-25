#ifndef GAME_DRAWEFFECTCOINFX_H
#define GAME_DRAWEFFECTCOINFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

struct DrawEffect;
void CoinJumpFx_SpawnSlots(struct DrawEffect *);
#ifdef __MWERKS__
void CoinJumpFx_UpdateParticleGrid(struct DrawEffect *fx, Vec pos, float scale, float alpha);
#else
/* The definition takes the struct by address; see docs/notes/port_abi.md. */
void CoinJumpFx_UpdateParticleGrid(struct DrawEffect *fx, const Vec *pos, float scale, float alpha);
#endif
#ifdef __MWERKS__
void Effect_BindRes25_Init(struct DrawEffect *);
#else
void Effect_BindRes25_Init(struct DrawEffect *); /* the definition's own type */
#endif
void Effect_BuildYawPitchScaleMtx_48(struct DrawEffect *effect, const struct Vec *position, float scale, float alpha);
void Effect_DustScatter_Update(struct DrawEffect *);
#ifdef __MWERKS__
void Effect_TwoChildRotate_FromPhase150(struct DrawEffect *fx, Vec pos, float size, float alpha);
#else
void Effect_TwoChildRotate_FromPhase150(struct DrawEffect *fx, Vec *pos, float size, float alpha);
#endif
void Effect_TwoChild_Res3C_3D_Init(struct DrawEffect *);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DrawEffect.h"

#ifdef __cplusplus
extern "C" {
#endif

void Effect_ApplyParentToChildPair_DcDe(struct DrawEffect *effect, float matrix[4][4], float alpha);
void Effect_ApplyUvScrollAlong_E4(struct DrawEffect *effect, const struct Vec *position, float scale, float alpha);
void Effect_BindRes31or34_Init(struct DrawEffect *effect);
void Effect_BindRes5Aor5B_AnimSpeed(struct DrawEffect *effect, float matrix[4][4], float phase);
void Effect_FourSpark_Res65_68_Update(struct DrawEffect *effect);
void Effect_KartTrailRes3A_Update(struct DrawEffect *effect);
void Effect_SeC2_PositionalUpdate(struct DrawEffect *effect);
void Effect_SparkSprayCompound_Init(struct DrawEffect *effect);
void Effect_SpinBurst_Update(struct DrawEffect *effect);
void Effect_TwoChildPlace_AndForward_E4(struct DrawEffect *effect, const struct Vec *position, float scale, float alpha);
void Effect_TwoChild_Res35_36_Init(struct DrawEffect *effect);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTCOINFX_H */
