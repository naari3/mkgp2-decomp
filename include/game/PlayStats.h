#ifndef GAME_PLAYSTATS_H
#define GAME_PLAYSTATS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

#ifndef PLAYSTATS_OWNER /* the callers' view; PlayStats.c defines it as `void PlayStats_AccumulatePlayTime(unsigned char catchUp)` */
void PlayStats_AccumulatePlayTime(int);
#endif
#ifndef PLAYSTATS_OWNER /* the callers' view; PlayStats.c defines it as `int PlayStats_BeginPlaySession(void)` */
void PlayStats_BeginPlaySession(void);
#endif
void PlayStats_IncCardRewrite(void);
void PlayStats_IncPlayCount(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void PlayStats_AccumulateCcClassPlay(void);
void PlayStats_AddTotalPlaySeconds(unsigned int seconds);
void PlayStats_Clear(void);
int PlayStats_EndPlaySession(void);
int PlayStats_TickActiveSessionSeconds(void);
void PlayStats_IncAllCupsCleared3rdMilestone(void);
void PlayStats_IncAllCupsClearedFinalMilestone(void);
void PlayStats_IncCardBuy(void);
void PlayStats_IncCardOut(void);
void PlayStats_IncCoinInserted(void);
void PlayStats_IncFreeCardService(void);
void PlayStats_IncServiceCredit(void);
void PlayStats_IncVsPeerCount(void);
void PlayStats_IncVsPlay(void);
void PlayStats_OnAllItemsUnlocked_Stub(void);
void PlayStats_OnMissionResult_Stub(void);
void PlayStats_OnMissionSceneInit_Stub(void);
void PlayStats_OnRace1stPlace_Stub(void);
void PlayStats_OnRaceSceneInit_Stub(void);
void PlayStats_PublishCoinCreditShadow(void);
int PlayStats_PublishStatsBlockShadow(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void PlayStats_LoadOrInitForBoot(void);
void PlayStats_ShutdownStub(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYSTATS_H */
