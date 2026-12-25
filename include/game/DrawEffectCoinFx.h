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

#endif /* GAME_DRAWEFFECTCOINFX_H */
