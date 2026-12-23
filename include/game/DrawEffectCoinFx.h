#ifndef GAME_DRAWEFFECTCOINFX_H
#define GAME_DRAWEFFECTCOINFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void CoinJumpFx_SpawnSlots(unsigned char *e);
#ifdef __MWERKS__
void CoinJumpFx_UpdateParticleGrid(void *fx, Vec pos, float scale, float alpha);
#else
/* The definition takes the struct by address; see docs/notes/port_abi.md. */
void CoinJumpFx_UpdateParticleGrid(void *fx, const Vec *pos, float scale, float alpha);
#endif
#ifdef __MWERKS__
void Effect_BindRes25_Init(void);
#else
void Effect_BindRes25_Init(void *fx); /* the definition's own type */
#endif
void Effect_BuildYawPitchScaleMtx_48(unsigned char *, struct Vec *, float, float);
void Effect_DustScatter_Update(void);
#ifdef __MWERKS__
void Effect_TwoChildRotate_FromPhase150(void *fx, Vec pos, float size, float alpha);
#else
void Effect_TwoChildRotate_FromPhase150(struct DrawEffect *fx, Vec *pos, float size, float alpha);
#endif
void Effect_TwoChild_Res3C_3D_Init(unsigned char *e);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTCOINFX_H */
