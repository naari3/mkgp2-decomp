#ifndef GAME_AUTO_ONKARTHIT_BLOCK_H
#define GAME_AUTO_ONKARTHIT_BLOCK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct BiribiriHitInfo;
struct CICar;
struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char CarObject_ApplyDriftBoost(void *car, int kind, float amount);
void CarObject_ApplyInput(void *, float, float, float, unsigned char);
float CarObject_CalcSpeedRatio(void *car);
void CarObject_FrameUpdate(void *, int);
struct KartDriver *CarObject_GetRenderObj(void *car);
float *CarObject_GetTransformMatrix(void *car);
void CarObject_HandleObstacleHit(void *car, struct BiribiriHitInfo *info);
void CarObject_Init(struct CICar*,int,int,int,int,unsigned char,int,int,unsigned char,float,float,float);
unsigned char CarObject_IsAirborne(void *kart);
void CarObject_SetMatrix(void *kart, void *mtx);
void CarObject_SetPosition(void *car, void *pos);
void CoinEvent_PlayResultSE(void *car, int pos);
float KartItem_GetCurrentSpeedWithBonus(void *car);
void KartItem_OnFallOffOrDeath(void *car);
void KartItem_RenderPipelinedWithEffects(void *car, int flag);
void KartItem_SetCarObjectField1c8Float(void *kart, float v);
void KartItem_TryArmBoostOnLanding(void *kart, int arg);
void KartItem_UpdateShadowBillboardAndViewport(void *, void *, int);
void KartMovement_SetSpeedScale(void *car, float scale);

#ifdef __cplusplus
}
#endif

#endif /* GAME_AUTO_ONKARTHIT_BLOCK_H */
