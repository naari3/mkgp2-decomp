#include "game/types/reg_args.h"
#include "game/RaceContext.h"
#ifndef GAME_SCENE_80163EF4_PRIVATE_H
#define GAME_SCENE_80163EF4_PRIVATE_H

#include "game/mapeffect/WeatherSystem.h"

#include "game/clsound/ClSound.h"

#include "game/Scene_80163C68Private.h"

struct Checkpoint163 { int pad0; float x, y, z; };

extern "C" {
extern int g_raceFrameCounterLo2digits, g_finalRacePosition, g_raceResultCode;
extern unsigned char g_raceEnded, g_rendererGateFlag, g_finalLapBannerShown, g_lapChangePending;
extern float g_raceTimeRemaining, g_bestLapTime, g_totalRaceTime;
extern void *g_weatherSystem;
extern const float g_attractFadeFrames;
extern const Vec demoZero1, demoZero2;
extern Vec g_playDemoEye, g_playDemoInterest;
int BattleRoulette_TickAndGetCounter();
struct RaceContextSlot *GetRaceContextPtr(void);
struct KartDriver;
float CalcSoundDirection(struct KartDriver *, void *, float *, int);
int KartMovement_GetCurrentItemId(struct KartDriver *);
unsigned char IsRaceStarted();
void CarObject_FrameUpdate(void *, int);
void ItemBox_ProcessPickup(void *, void *, int, int, int, float);
void RankingMgr_UpdatePositions(void *);
Checkpoint163 *Path_LookupCheckpointOffset(void *, int, int);
unsigned char JObj_IsForwardDotBelowThreshold(struct KartDriver *, Vec *, Vec *);
void Jyugemu_ReverseFlag_SetState(void *, int);
void CollisionMgr_Update(void *);
void PathManager_UpdateAll(void *);
void Jyugemu_Flag_Tick(void *);
void Jyugemu_ReverseFlag_Tick(void *);
void LapBannerScene_UpdateAndDriveAnim(void *);
void TransitionEffect_Tick(void *);
void CoinJumpFlasher_SetArmed(void *, int);

int GetKartSlotCharId(int);
void RaceResult_StoreLatest(int, int, float, float);
int RaceResult_InsertSortedRank(int, int, float, float);
void SetRaceResultLatestPtr(REG_ARGS1(void *p));
void CObj_SetMode(clCamera *, int);
void Jyugemu_Flag_SetKartDriver(void *, void *);
void KartMovement_ResetOnGoal(struct KartDriver *);
void KartMovement_ResetOnTimeout(struct KartDriver *);
void LapBannerScene_TriggerBannerAnim(void *);
void clItemBoxManager_Update(void *);
void CoinSystem_TimedUpdate();
float Saturate_Double(float, float, float);
}
#endif
