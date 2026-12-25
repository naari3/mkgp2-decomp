#ifndef GAME_DRAWEFFECTITEMFX_H
#define GAME_DRAWEFFECTITEMFX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

struct DrawEffect;
#ifdef __cplusplus
extern "C" {
#endif

void Effect_Res76_MatrixSource_Init(struct DrawEffect *);
void Effect_TwoChild_Res8F_Update(struct DrawEffect *);
void VfxEffect_UpdateChildSpinMatrix_Helper(struct DrawEffect *self, const void *matrix);
void VfxEffect_UpdateTwoChildSpinAndSound_Helper(struct DrawEffect *self, const struct Vec *position, float scale, float alpha);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void Effect_KartJoint15_Res7B_Update(struct DrawEffect *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTITEMFX_H */
