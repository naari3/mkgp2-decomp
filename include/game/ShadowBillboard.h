#ifndef GAME_SHADOWBILLBOARD_H
#define GAME_SHADOWBILLBOARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void ShadowBillboard_SetHeightOffset(struct ShadowBillboard *sb, float value);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec3.h"

struct LineCam;

#ifdef __cplusplus
extern "C" {
#endif

void FinalLapCoinJump_SetEnable(struct ShadowBillboard *sb, int enabled);
void Mtx34_Orthonormalize(float (*m)[4]);
void ShadowBillboard_BeginBoostScale(struct ShadowBillboard *sb);
void ShadowBillboard_BeginFadeCleanup(struct ShadowBillboard *sb);
int ShadowBillboard_IsRenderReady(struct ShadowBillboard *sb);
void ShadowBillboard_SetFixedPosition(struct ShadowBillboard *sb, const Vec3 *v);
void ShadowBillboard_SetHoldMode(struct ShadowBillboard *sb, int value);
void ShadowBillboard_SetTargetSaturation(struct ShadowBillboard *sb, float value);
void ShadowBillboard_StepSimple(struct ShadowBillboard *sb, void *lineCam, void *worldObj);
void ShadowBillboard_Tick(struct ShadowBillboard *sb, struct LineCam *lineCam, void *worldObj);
int ShadowBillboard_TriggerSpinFlash(struct ShadowBillboard *sb);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SHADOWBILLBOARD_H */
