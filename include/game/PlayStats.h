#ifndef GAME_PLAYSTATS_H
#define GAME_PLAYSTATS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void PlayStats_AccumulatePlayTime(unsigned char catchUp);
int PlayStats_BeginPlaySession();
void PlayStats_IncCardRewrite();
void PlayStats_IncPlayCount();

void PlayStats_AccumulateCcClassPlay();
void PlayStats_AddTotalPlaySeconds(unsigned int seconds);
void PlayStats_Clear();
int PlayStats_EndPlaySession();
int PlayStats_TickActiveSessionSeconds();
void PlayStats_IncAllCupsCleared3rdMilestone();
void PlayStats_IncAllCupsClearedFinalMilestone();
void PlayStats_IncCardBuy();
void PlayStats_IncCardOut();
void PlayStats_IncCoinInserted();
void PlayStats_IncFreeCardService();
void PlayStats_IncServiceCredit();
void PlayStats_IncVsPeerCount();
void PlayStats_IncVsPlay();
void PlayStats_OnAllItemsUnlocked_Stub();
void PlayStats_OnMissionResult_Stub();
void PlayStats_OnMissionSceneInit_Stub();
void PlayStats_OnRace1stPlace_Stub();
void PlayStats_OnRaceSceneInit_Stub();
void PlayStats_PublishCoinCreditShadow();
int PlayStats_PublishStatsBlockShadow();

void PlayStats_LoadOrInitForBoot();
void PlayStats_ShutdownStub();
void PlayStats_IncTaBestRecord();
void PlayStats_IncTaPlay();

}

#endif /* GAME_PLAYSTATS_H */
