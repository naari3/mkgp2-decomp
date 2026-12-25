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
void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(struct DrawEffect *self);
void DrawEffect_Cb_UVScroll_Tick(struct DrawEffect *self);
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

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

void DrawEffect_Cb_ItemBoxBurstSpawner(struct DrawEffect *self);
void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(struct DrawEffect *self);
void DrawEffect_Cb_KartShadow_TwoSlot(struct DrawEffect *self);
void DrawEffect_Cb_KartVfx4B_StubInit(struct DrawEffect *self);
void DrawEffect_Cb_RalySmokeSpawner_4Wheel(struct DrawEffect *self);
void DrawEffect_KartImpactRing_AdvanceByVfxDelta(struct DrawEffect *self, const struct Vec *origin, float speed, float alpha);
void DrawEffect_KartImpactRing_SpawnFromVfx(struct DrawEffect *self, void *mtx);
void DrawEffect_KartItemTrail_ExplodeAndPropagate(struct DrawEffect *self, const void *mtx, float alpha);
void Effect_Burst_Res8F_Update(struct DrawEffect *effect);
void Effect_Explosion_Compound_Update(struct DrawEffect *effect);
void Effect_KartAttach_Res59_Update(struct DrawEffect *effect);
void Effect_KartJoint12_3Stage_Update(struct DrawEffect *effect);
void Effect_Res5F_Init(struct DrawEffect *effect);
void Effect_Res7Eor62_Variant_Init(struct DrawEffect *effect);
void VfxEffect_UpdateChildPosScaleAlpha_Helper(struct DrawEffect *self, const struct Vec *pos, float scale, float alpha);
void VfxEffect_UpdateChildVisScale_Helper(struct DrawEffect *self, const struct Vec *position, float scale, float alpha);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTITEMFX_H */
