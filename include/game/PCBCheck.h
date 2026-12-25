#ifndef GAME_PCBCHECK_H
#define GAME_PCBCHECK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PcbSyncSnapshot;
struct CommRingEntry;
struct CommKartSlot;
struct CommCpuSlot;
struct PcbLinkSlot;

#ifdef __cplusplus
extern "C" {
#endif

void CommBroadcast_ClearTable(void);
int DrawLinkErrorOverlay(void);
int CountPeersInBattleWithRole(int role);
int CountPeersWithRole(int role);
#ifndef PCBCHECK_OWNER /* defined returning int; the callers read a byte */
unsigned char IsSyncReached(void);
#endif
unsigned char PCBComm_ConfirmHostBattle(void);
int PCBComm_Init(void);
int PCBComm_PackAndTriggerCardSnapshot(void);
int PCBComm_PromoteToClientConfirmed(void);
#ifndef PCBCHECK_OWNER
/* The callers pass ints; the definition takes two unsigned chars. */
int PCBComm_Process(int receive, int send);
#endif
void PCBComm_SetEntryPressed(void);
int PcbComm_Shutdown(void);
void SyncSlot_Reset(void);
int ResetIOPorts(void);
#ifndef PCBCHECK_OWNER
/* The callers read the slot as bytes; PCBCheck.c defines it returning
 * PcbLinkSlot * (types/PcbLinkSlot.h) and defines PCBCHECK_OWNER. */
struct PcbLinkSlot *PcbSlot_GetByIndex(int pcbIdx);
#endif
int PcbSlot_GetSceneByIndex(int pcbIdx);
#ifndef PCBCHECK_OWNER /* defined returning int; the callers read a byte */
unsigned char PcbSlot_IsReadyByIndex(int);
#endif
void PcbSlot_ResetScratchAreas(void);
float PcbSyncTable_GetMyValue(void);
unsigned char *PcbSyncTable_Ptr(void);
#ifndef PCBCHECK_OWNER /* defined returning int; the callers read a byte */
int PcbSync_AnyPeerAtState5(void);
#endif
int PcbSync_CountJoinedPcbsAdvancedKarts(void);
int SyncSlot_ApplyCourseChoice(void);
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
extern unsigned int g_pcbCreditChanged;
extern unsigned char g_pcbLinkError;
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct CommCpuSlot;
struct CommKartSlot;
struct CommRingEntry;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char CommBroadcast_ScanForMySyncMatch(void);
void CommBroadcast_SetKartRankNibble(int kart, int rank);
float PcbSyncTable_LookupValueByState(int state);
int PcbSyncTable_MyFlagIsSet(void);
int PcbSync_AlwaysZero_Stub(void);
int PcbSync_CountJoinedPcbs(void);
int PcbSync_CountPeersAtSyncTargetPair_0_or_1(void);
int PcbSync_CountPeersAtSyncTargetPair_1_or_2(void);
struct CommRingEntry *RingBuffer_GetEntryHead(void);
struct CommKartSlot *RingBuffer_GetKartSlot(int kartIdx);
struct CommCpuSlot *RingBuffer_GetRankSlot(int kartIdx);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

extern unsigned char g_pcbSyncReady;

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int BootNotice_CheckEnterCondition(void);
void DebugOverlay_DumpPcbState(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PCBCHECK_H */
