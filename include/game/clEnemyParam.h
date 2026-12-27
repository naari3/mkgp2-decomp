#ifndef GAME_CLENEMYPARAM_H
#define GAME_CLENEMYPARAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartTuningEntry;
struct GPSpeedParams;
typedef struct clEnemyParam clEnemyParam;

#ifdef __cplusplus
extern "C" {
#endif

/* The parameter object is a singleton; these read the tables and ignore it. */
clEnemyParam *GetEnemyParam(void);
void clEnemyParam_Release(void);
void clEnemyParam4Player_Release(void); /* the four-player parameter singleton */

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"
#ifdef __cplusplus
class clEnemyThink;
#else
typedef struct clEnemyThink clEnemyThink;
#endif

#ifdef __cplusplus
extern "C" {
#endif

float AI_CalcDistanceSpeedBonus(int, int, int);
float AI_CalcLapSpeedBonus(int, int, int, int);
unsigned char AI_CheckItemSuppression(int, int, int);
unsigned char AI_CheckTargetInRange(int, Vec *, Vec *, float);
int AI_GetHitCooldown(int kart);
unsigned char AI_RollItemUseProbability(int);
int EnemyParam_RollRandRange(clEnemyThink *self);
int EnemyRunChance_GetFrames(int);
float EnemyRunChance_GetRate(int);
int EnemyRunChance_Pick(int);
int GroupBonusRule_Find(void);
float GroupBonusRule_GetBonus(int);
int GroupBonusRule_GetMinCount(int);
float GroupBonusRule_GetRadius(int);
float LateralOffset_GetMagnitude(int kart);
int PathRule_FindNext(int, int);
int PathRule_GetKind(int);
int PathRule_GetPath(int);
int RivalAvoidance_CalcPattern(int kart, int rank, float distance);
int RivalPattern_GetAvoidMode(int);
int RivalPattern_GetAvoidTimer(int);
float RivalPattern_GetMagnitude(int);
struct clEnemyParam4Player *clEnemyParam4Player_Get(void);
float clEnemyParam4Player_GetBonkPenalty(struct clEnemyParam4Player *self);
int clEnemyParam4Player_GetBonkPenaltyFrames(struct clEnemyParam4Player *self);
float clEnemyParam4Player_GetBoostBonus(struct clEnemyParam4Player *self);
float clEnemyParam4Player_GetBrakePenalty(struct clEnemyParam4Player *self);
float clEnemyParam4Player_GetHitPenalty(struct clEnemyParam4Player *self);
int clEnemyParam4Player_GetHitPenaltyFrames(struct clEnemyParam4Player *self);
float clEnemyParam4Player_GetLeadGap(struct clEnemyParam4Player *self);
float clEnemyParam4Player_GetTrailGap(struct clEnemyParam4Player *self);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern int g_tableVariant;
extern char kAIKartSpeedScales[];
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/clEnemyParam.h"
extern "C" {
#endif
/* Methods of clEnemyParam (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
int *AI_GetItemList(clEnemyParam *, int, int, int, int);
struct KartTuningEntry *GetKartTuningEntry(clEnemyParam *, int, int, int);
struct GPSpeedParams *GetKartTuningGPSpeedParams(clEnemyParam *, int, int, int);
float GetKartTuningSpeedFactor(clEnemyParam *, int, int, int);
float GetBaseSpeedMax(clEnemyParam *, int, int);
float GetBaseSpeedMin(clEnemyParam *, int, int);
void clEnemyParam_FillItemListIds(clEnemyParam *param, int mode, int cup, int round);
unsigned char EnemyParam_IsDebugTextOn(struct clEnemyParam *);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYPARAM_H */
