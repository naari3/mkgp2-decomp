#ifndef GAME_PCBCHECK_H
#define GAME_PCBCHECK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PcbSyncSnapshot;

#ifdef __cplusplus
extern "C" {
#endif

void CommBroadcast_ClearTable(void);
int CountPeersInBattleWithRole(int role);
int CountPeersWithRole(int role);
unsigned char IsSyncReached(void);
unsigned char PCBComm_ConfirmHostBattle(void);
void PCBComm_Init(void);
void PCBComm_PackAndTriggerCardSnapshot(void);
void PCBComm_Process(int a, int b);
void PCBComm_SetEntryPressed(void);
void PcbComm_Shutdown(void);
unsigned char *PcbSlot_GetByIndex(int pcbIdx);
unsigned int PcbSlot_GetSceneByIndex(int pcbIdx);
unsigned char PcbSlot_IsReadyByIndex(int);
void PcbSlot_ResetScratchAreas(void);
float PcbSyncTable_GetMyValue(void);
unsigned char *PcbSyncTable_Ptr(void);
signed char PcbSync_AnyPeerAtState5(void);
int PcbSync_CountJoinedPcbsAdvancedKarts(void);
void SyncSlot_ApplyCourseChoice(void);
unsigned char *SyncSlot_GetHostSend(void);
struct PcbSyncSnapshot *SyncSlot_GetRecv(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern int g_pcbCreditChanged;
extern unsigned char g_pcbLinkError;
#ifdef __cplusplus
}
#endif

#endif /* GAME_PCBCHECK_H */
