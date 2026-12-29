#ifndef GAME_CLENEMYPARAM_H
#define GAME_CLENEMYPARAM_H

#include "game/types/Vec.h"
#include "game/types/clEnemyParam.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartTuningEntry;
struct GPSpeedParams;
typedef struct clEnemyParam clEnemyParam;

extern "C" {

/* The parameter object is a singleton; these read the tables and ignore it. */
clEnemyParam *GetEnemyParam(void);
void clEnemyParam_Release(void);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clEnemyThink;

extern "C" {

float AI_CalcDistanceSpeedBonus(int, int, int);
float AI_CalcLapSpeedBonus(int, int, int, int);
int PathVariant_Select(int rank);
unsigned char AI_CheckItemSuppression(int, int, int);
unsigned char AI_CheckTargetInRange(int, Vec, Vec, float);
int AI_GetHitCooldown(int kart);
unsigned char AI_RollItemUseProbability(int rank);
int EnemyParam_RollRandRange(clEnemyThink *self);
int EnemyStartDash_GetFrames(int);
float EnemyStartDash_GetSpeed(int);
int EnemyStartDash_Pick(int);
int GroupBonusRule_Find(void);
float GroupBonusRule_GetBonus(int);
int GroupBonusRule_GetMinCount(int);
float GroupBonusRule_GetRadius(int);
float LateralOffset_GetMagnitude(int rank);
int PathRule_FindNext(int rank, int prev);
int PathRule_GetKind(int);
int PathRule_GetPath(int);
int RivalAvoidance_CalcPattern(int rank, int rivalDriver, float distance);
int RivalPattern_GetAvoidMode(int);
int RivalPattern_GetAvoidTimer(int);
float RivalPattern_GetMagnitude(int);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern int g_aiLapBonusSet;
extern const float kAIKartSpeedScales[8]; /* the eight karts' speed scales (AI_CalcLapSpeedBonus_pool.h) */
}

#endif /* GAME_CLENEMYPARAM_H */
