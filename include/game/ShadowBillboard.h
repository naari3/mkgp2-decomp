#ifndef GAME_SHADOWBILLBOARD_H
#define GAME_SHADOWBILLBOARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void PlayCamera_SetHeightOffset(struct ShadowBillboard *sb, float value);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"

struct LineCam;

#ifdef __cplusplus
extern "C" {
#endif

void FinalLapCoinJump_SetEnable(struct ShadowBillboard *sb, int enabled);
void Mtx34_Orthonormalize(float (*m)[4]);
void PlayCamera_BeginBoostScale(struct ShadowBillboard *sb);
void PlayCamera_BeginFadeCleanup(struct ShadowBillboard *sb);
int PlayCamera_IsRenderReady(struct ShadowBillboard *sb);
void PlayCamera_SetFixedPosition(struct ShadowBillboard *sb, const Vec *v);
void PlayCamera_SetHoldMode(struct ShadowBillboard *sb, int value);
void PlayCamera_SetTargetSaturation(struct ShadowBillboard *sb, float value);
void PlayCamera_StepSimple(struct ShadowBillboard *sb, void *lineCam, void *worldObj);
void PlayCamera_Tick(struct ShadowBillboard *sb, struct LineCam *lineCam, void *worldObj);
int PlayCamera_TriggerSpinFlash(struct ShadowBillboard *sb);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SHADOWBILLBOARD_H */
