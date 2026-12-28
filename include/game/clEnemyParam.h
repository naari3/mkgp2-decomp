#ifndef GAME_CLENEMYPARAM_H
#define GAME_CLENEMYPARAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartTuningEntry;
struct GPSpeedParams;
typedef struct clEnemyParam clEnemyParam;

extern "C" {

/* The parameter object is a singleton; these read the tables and ignore it. */
clEnemyParam *GetEnemyParam(void);
void clEnemyParam_Release(void);
void clEnemyParam4Player_Release(void); /* the four-player parameter singleton */

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"
class clEnemyThink;

extern "C" {

float AI_CalcDistanceSpeedBonus(int, int, int);
float AI_CalcLapSpeedBonus(int, int, int, int);
unsigned char AI_CheckItemSuppression(int, int, int);
unsigned char AI_CheckTargetInRange(int, Vec, Vec, float);
int AI_GetHitCooldown(int kart);
unsigned char AI_RollItemUseProbability(int);
int EnemyParam_RollRandRange(struct clEnemyThink *self);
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

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern int g_tableVariant;
extern char kAIKartSpeedScales[];
}

#include "game/types/clEnemyParam.h"

#endif /* GAME_CLENEMYPARAM_H */
