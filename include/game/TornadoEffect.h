#ifndef GAME_TORNADOEFFECT_H
#define GAME_TORNADOEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TornadoEffect;

#ifdef __cplusplus
extern "C" {
#endif

void KartBody_SetWarpTransitFlag(void *kartBody, int enabled);
void TireEffect_ResetSpin(struct TornadoEffect *t, float a, float b);
void TornadoEffect_ApplyItemVisual_Compact(void *, int, int);
void TornadoEffect_ApplyItemVisual_Primary(void *, int);
void TornadoEffect_ApplyItemVisual_Secondary(void *fx, int itemId, int flag);
void TornadoEffect_ResumeTireEffect(struct TornadoEffect *t, float f);
float TornadoEffect_GetSpinAngle(void *effect);
void TornadoEffect_SetTerrainTypes(struct TornadoEffect *t, int a, int b);
void TornadoEffect_SetFullTireStrength(void *, int);
void TornadoEffect_SuppressTireEffect(struct TornadoEffect *t);
void TornadoEffect_SetTireStrengthAndRate(void *obj, float a, float b);
void TornadoEffect_SubmitRender(void *);
void TornadoEffect_Tick(void *obj, int score);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TORNADOEFFECT_H */
