#ifndef GAME_TORNADOEFFECT_H
#define GAME_TORNADOEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TornadoEffect;

#ifdef __cplusplus
extern "C" {
#endif

void TornadoEffect_SetWarpTransit(struct TornadoEffect *e, unsigned char on);
void TornadoEffect_ResetTireStrength(struct TornadoEffect *t, float a, float b);
void TornadoEffect_ApplyItemVisual_Compact(struct TornadoEffect *fx, int, int);
void TornadoEffect_ApplyItemVisual_Primary(struct TornadoEffect *fx, int);
void TornadoEffect_ApplyItemVisual_Secondary(struct TornadoEffect *fx, int itemId, int flag);
void TornadoEffect_ResumeTireEffect(struct TornadoEffect *t, float f);
float TornadoEffect_GetSpinAngle(struct TornadoEffect *effect);
void TornadoEffect_SetTerrainTypes(struct TornadoEffect *e, unsigned int a, unsigned int b);
void TornadoEffect_SetFullTireStrength(struct TornadoEffect *e, unsigned char on);
void TornadoEffect_SuppressTireEffect(struct TornadoEffect *t);
void TornadoEffect_SetTireStrengthAndRate(struct TornadoEffect *obj, float a, float b);
void TornadoEffect_SubmitRender(struct TornadoEffect *fx);
void TornadoEffect_Tick(struct TornadoEffect *obj, int score);
void TornadoEffect_SetMatrixRow(struct TornadoEffect *e, float x, float y, float z);
void TornadoEffect_SetSquashY(struct TornadoEffect *e, float y);
void TornadoEffect_SetSecondaryVisualState(struct TornadoEffect *e, int v, unsigned char reset);
void TornadoEffect_SetSpinAngle(struct TornadoEffect *e, float v);
void TornadoEffect_SetSteer(struct TornadoEffect *e, float v);
void TornadoEffect_SetTargetLean(struct TornadoEffect *e, float v);
void TornadoEffect_StartWarpTransit(struct TornadoEffect *e);
void TornadoEffect_TriggerWheelScaleAnim(struct TornadoEffect *e, float v);
void TornadoEffect_SetModelMatrix(struct TornadoEffect *e, const float *m);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TornadoEffect;

#ifdef __cplusplus
extern "C" {
#endif

void TornadoEffect_TriggerShadowArea(struct TornadoEffect *obj);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TORNADOEFFECT_H */
