#ifndef GAME_EFFECTSTEERING_H
#define GAME_EFFECTSTEERING_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/EffectSteering.h"

#ifdef __cplusplus
extern "C" {
#endif

float EffectSpeed_TickAndGet(struct EffectSteering *s);
unsigned char EffectState_HasContent(struct EffectSteering *s);
void EffectState_ReleaseAndClear(struct EffectSteering *s);
int EffectSteering_InitForDelay(struct EffectSteering *self, int sample_count, float duration);
int EffectSteering_InitForLock(struct EffectSteering *self, float duration, float value);
int EffectSteering_InitForScale(struct EffectSteering *self, float duration, float value);
int EffectSteering_InitForShake(struct EffectSteering *self, float duration, float value, float cycle, float final_value);
int EffectSteering_InitForSplit(struct EffectSteering *self, int value, float duration);
int EffectSteering_InitForVibrate(struct EffectSteering *self, float duration, float value, float input_duration);
int EffectSteering_InitForVibrate_Untimed(struct EffectSteering *self, float duration, float value);
int EffectSteering_InitForViscosity(struct EffectSteering *self, float duration, float value8, float value10, float valueC, float value14, float value18);
int EffectSteering_InitForViscosity_Uniform(struct EffectSteering *self, float duration, float uniform_value, float value18);
void EffectSteering_SetInputViscosityTarget(struct EffectSteering *self, float value);

#ifdef __cplusplus
}
#endif

#endif /* GAME_EFFECTSTEERING_H */
