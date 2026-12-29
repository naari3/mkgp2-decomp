#ifndef GAME_CLENEMYPARAM_H
#define GAME_CLENEMYPARAM_H

#include "game/types/Vec.h"
/* The enemy item-list table GetEnemyParam creates on first use (six list
 * ids, -1 = none); clEnemyParam::FillItemListIds fills it per race. The
 * constructor and the destructor are defined where it is used (clEnemyParam.cpp). */
typedef struct clEnemyParam clEnemyParam;
struct clEnemyParam {
    inline clEnemyParam();
    inline ~clEnemyParam();
    void FillItemListIds(int mode, int cup, int round);
    int *GetItemList(int mode, int cup, int round, int kart);
    struct GPSpeedParams *GetKartTuningGPSpeedParams(int cup, int round, int kart);
    float GetKartTuningSpeedFactor(int cup, int round, int kart);
    struct KartTuningEntry *GetKartTuningEntry(int cup, int round, int kart);
    float GetBaseSpeedMax(int cup, int round);
    float GetBaseSpeedMin(int cup, int round);
    bool IsDebugTextOn();
    int itemListIds[6];
};

/* clEnemyParam4Player (the name is in its _ct/_dt debug strings): an empty
 * singleton whose getters read the per-course GP tuning for the current cup,
 * cc class and round. The constructor and the destructor are defined in clEnemyParam.cpp. */
struct clEnemyParam4Player {
    unsigned char dummy;

    inline clEnemyParam4Player();
    inline ~clEnemyParam4Player();
    int GetHitPenaltyFrames();
    float GetHitPenalty();
    int GetBonkPenaltyFrames();
    float GetBonkPenalty();
    float GetTrailGap();
    float GetBrakePenalty();
    float GetLeadGap();
    float GetBoostBonus();
    static void Release(void);
    static clEnemyParam4Player *Get(void);
};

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
