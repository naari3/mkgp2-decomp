#ifndef GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
#define GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
/* The path manager's per-kart entries (types/PathEntry.h) and the karts
 * they track (types/KartDriver.h), as UpdateAll uses them. */
#include "game/types/PathEntry.h"
#include "game/types/KartDriver.h"
typedef struct UpdateManager {
    char cursor[0x10];
    PathEntry entries[8];
    int bonusLap;
} UpdateManager;
extern int g_gameMode, g_cupId, g_longRoundFlag, g_reverseRoundFlag;
extern int g_totalLaps, g_currentLap, g_finalRacePosition, g_courseObjectLap;
extern unsigned char g_isCommHost, g_playDemoActive, g_lapChangePending;
extern float g_raceTimeRemaining, g_lapBonusTimeDelta, g_currentLapTime;
extern float g_bestLapTime, g_totalRaceTime;
extern const float lbl_806D24E8, lbl_806D2504, lbl_806D2508, lbl_806D250C;
extern const float DANGER;
extern const double lbl_806D24F0, lbl_806D24F8;
float *GetFinishLineSegment(void);
int GetDisplayBufferIndex(void);
int PathManager_HasPathLoaded(void *);
int Path_GetTotalCount(void *);
int Waypoint_FindBestAhead(void *, int, int, int, float, float, float, float *);
signed char CommBroadcast_GetKartLap(int);
void CommBroadcast_SetKartLap(int, signed char);
int CommBroadcast_GetKartRankNibble(int);
void CommBroadcast_SetKartRankNibble(int, int);
unsigned char Math_Segment2DIntersect(float, float, float, float, float, float, float, float, float *, float *);
void CoinEvent_PlaySE_0x13(void *);
int KartMovement_CalcFinishPosition(KartDriver *, int);
void KartMovement_ResetOnGoal(KartDriver *);
void KartMovement_ResetOnTimeout(KartDriver *);
void KartItem_OnFallOffOrDeath(void *);
void CoinJumpFlasher_SetArmed(void *, int);
void CoinEvent_PlayResultSE(void *, int);
void KartItem_SetByte2b8(KartDriver *, int);
int IsTimerModeEnabled(void);
unsigned char IsRaceStarted(void);
void KartMovement_SetRemainingLaps(KartDriver *, int);
void CoinEvent_PlayAlternatingSE(void *);
#endif
