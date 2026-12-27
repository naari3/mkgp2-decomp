/*
 * The link between the cabinets, 0x8008299C..0x80086A0C: this cabinet's state
 * is broadcast to the other three, theirs is received, the host computes what
 * all must agree on (class, course, items, start order), and the race runs
 * from a ring of input entries. Also the boot-time link check, the debug
 * overlay and the "link error" message.
 *
 * Messages (TCPConn_EnqueueMessage types):
 *   1 PcbBroadcast      what a cabinet says about itself
 *   2 CommRingEntry     the host's race entry (karts, CPU karts, ranks, laps)
 *   3 PcbBlockMessage   one 0x200-byte block of the display context
 *   4 PcbSyncSnapshot   the host's decisions
 *   5 PcbSyncTable      where each cabinet is, and the entry countdowns
 *   6 CardRow           a packed player card
 *
 * The functions are written last address first (-inline deferred,auto):
 * PCBComm_Init, PCBComm_ComputeSyncState and PcbSync_CountJoinedPcbsAdvancedKarts
 * hold expanded calls of functions with a higher address. Functions marked
 * "no symbol" are expanded everywhere; their names are guesses.
 */
#define PCBCHECK_OWNER
#define ALLCUPSCLEARED3RD_INT
#include "game/PCBCheck.h"
#include "game/clFlow.h"
#include "game/GameIds.h"
#include "game/types/pcb_link.h"
#include "game/types/bitfields.h"
#include "game/types/clInputInterface.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/CommRing.h"
#include "game/types/PlayerData.h"
#include "game/types/PcbListener.h"
#include "game/DisplayContext.h"
#include "game/types/BackupData.h"
#include "game/clGame.h"
#include "game/InputMgr.h"
#include "game/BootDispatcher.h"
#include "game/QuantizeInput.h"
#include "game/PlayerData_AllCupsCleared3rd.h"
#include "game/TCPListenPoll.h"
#include "game/PcbConn.h"
#include "game/PcbListener.h"
#include "game/types/reg_args.h"
#include "game/types/mem_fns.h"
#include "game/os_time.h"
#include "game/MemoryManager_Alloc.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/PlayerDataCard.h"
#include "game/Profiler.h"
#include "game/DVDLoad.h"
#include "game/SpriteHandle.h"
#include "game/Backup.h"
#include "game/types/ScopedTimer.h"
#include "game/speed_curves.h" /* its tables open this unit's .rodata */

/* Message 1, what every cabinet sends about itself: the first 0x2C bytes of
 * its link slot and one input sample. */
struct PcbBroadcast {
    PcbLinkHeader hdr;
    PcbLinkInfo info;
    /* 0x2C */ float steering, accelerator, brake;
    /* 0x38 */ unsigned int buttons;
    /* 0x3C */ unsigned char pad3C[0x12];
    /* 0x4E */ unsigned char queued; /* ring entries not yet used */
    /* 0x4F */ unsigned char tail[5];
};
/* Message 5: the sync target and role of each cabinet, and its countdown. */
struct PcbSyncTable {
    /* 0x00 */ unsigned char scenes[4];
    /* 0x04 */ unsigned char roles[4];
    /* 0x08 */ float timers[4];
    /* 0x18 */ unsigned char ready;
    /* 0x19 */ unsigned char tail[3];
};
/* Message 3: one block of the display context. */
struct PcbBlockMessage {
    int index;
    unsigned char data[0x200];
};
/* Message 6: a packed player card. */
typedef unsigned char CardRow[0x45];

/* TCPConn is a plain C struct; the connections are allocated with a
 * C++ constructor (PcbConn_MarkDisabled, 0x80087880). */
struct TCPConnObject {
    TCPConn conn;
    TCPConnObject();
};

/* Two karts per byte (CommRingEntry::rankNibbles). */
struct CommRankNibbles {
    BITFIELDS2(signed char kart0:4, signed char kart1:4)
    BITFIELDS2(signed char kart2:4, signed char kart3:4)
};

struct CardPointers { CardRow *row[4]; };

#define PCB_SLOT_SCENE(s) PCB_HDR_SCENE((s)->hdr.word)
#define PCB_IS_JOINED(s, i, self) ((i) == (self) || ((s)->flags.byte.sendUp && (s)->flags.byte.recvUp))

#include "game/types/TextManager.h"
#include "game/TextRenderer_Draw.h"

extern "C" {
int rand(void);
long long __div2i(long long numerator, long long denominator); /* compiler runtime helper, no header */
int CardSnapshot_ResolveCommonItems(CardRow **rows);
void DisplayContext_Dtor(struct DisplayContext *self, int del);
void DisplayContext_Init(REG_ARGS1(void *self)); /* register-argument view (game/types/reg_args.h): the constructor of BootDispatcher's DisplayContext, called with the buffer still in r3 */

/* .sbss 0x806D1188..0x806D11D0 */
unsigned int g_pcbLastUpdateTick;      /* OSGetTick of the last PCBComm_Process update */
signed char g_pcbSyncPhasePerPcb[4];
unsigned char g_pcbCommEnabled;
unsigned char g_pcbLinkError;
unsigned char g_pcbSyncReady;
unsigned char g_flowTitleActive;
unsigned char g_confirmFlag;
int g_myPcbId;
int g_ringReadIdx;
int g_ringWriteIdx;
unsigned int g_pcbEntryPressed;
unsigned int g_pcbCreditChanged;
unsigned char g_pcbCommUnusedFlag;     /* only cleared, by PCBComm_Init */
unsigned char *g_localDisplayContext;
PcbListener *g_pcbListener;
DisplayContext *g_bootPcbCheckDisplay;
int g_bootPcbCheckFrames;              /* boot check countdown, 3600 frames */
float g_pcbSyncPhaseTimers[2];         /* seconds left: [0] phase 1 (15 s), [1] phase 5 (20 s) */
long long g_pcbSyncPhaseStartTime;     /* OSGetTime when phase 5 began counting */

/* .bss 0x805A5EC0..0x805AC290 */
PcbBlockMessage g_pcbBlockMessage;
PcbBroadcast g_pcbBroadcastSlot;
PcbSyncTable g_pcbSyncTable;
TCPConn *g_pcbOutgoingConns[4];
TCPConn *g_pcbIncomingConns[4];
PcbLinkSlot g_pcbLinkSlots[4];
CardRow g_pcbCardSnapshots[4];
CommRingEntry g_ringBufferBase[64];
PcbSyncSnapshot g_pcbHostSnapshots[2]; /* [0] received, [1] the host's own */

/* 1: the next built packet takes the next sequence number. Clear until the
 * first packet is taken. */
unsigned char g_pcbSequenceAdvance = 1;

void PCBComm_BuildBroadcastSlot(void);
int PCBCheck_ProcessLinks(void);
int PCBCheck_RecvLinkData(unsigned char advanceRead);
int PCBComm_SendToAllPeers(void);
int PCBComm_ComputeSyncState(void);
int PCBComm_UpdateSyncPhase5(void);
int PCBComm_UpdateSyncPhase1(void);
int CountPeersWithRole(int role);

/* no symbol */
static inline void PCBCheck_ClearSlotData(PcbLinkSlot *slot, int index)
{
    int j;
    if (index >= 0 && index < 4) {
        if (slot->flags.byte.local == 1) {
            slot->readIndex = 0;
            slot->writeIndex = 2;
        } else {
            slot->readIndex = 0;
            slot->writeIndex = 1;
        }
        memset(slot, 0, 0x2C);
        for (j = 0; j < 64; ++j) {
            memset(slot->samples[j], 0, 0x28);
        }
    }
}

/* Opens slot i's connection to its cabinet. No symbol. */
static inline void PCBCheck_InitSlot(PcbLinkSlot *slot, int i)
{
    int id;
    if (i < 0 || i >= 4) return;
    id = i + 1;
    PCB_FLAGS_SET_ID(slot->flags, half, id);
    slot->flags.byte.sendUp = 0;
    slot->flags.byte.recvUp = 0;
    slot->timeout = 0;
    slot->flags.byte.blocks = 0;
    slot->flags.byte.cardPending = 0;
    slot->flags.byte.received = 1;
    if (PCB_FLAGS_ID(slot->flags, half) == g_myPcbId) {
        slot->flags.byte.local = 1;
        slot->primary = 0;
        slot->secondary = 0;
    } else {
        slot->flags.byte.local = 0;
        slot->primary = g_pcbOutgoingConns[id - 1];
        slot->secondary = 0;
        TCPConn_Close(slot->primary);
        TCPConn_Init(slot->primary, i + 1, -1, TCPCONN_SEND);
    }
    PCBCheck_ClearSlotData(slot, i);
}

int PCBComm_Init(void)
{
    if (g_pcbCommEnabled == 1) return 0;
    int myId = (signed char)g_backupData.cabinet;
    g_pcbCommEnabled = 1;
    g_pcbLinkError = 0;
    g_pcbSyncReady = 0;
    g_pcbSequenceAdvance = 1;
    g_flowTitleActive = 0;
    g_confirmFlag = 0;
    g_myPcbId = myId;
    g_pcbListener = new PcbListener;
    g_localDisplayContext = 0;
    g_pcbEntryPressed = 0;
    g_pcbCreditChanged = 0;
    g_pcbCommUnusedFlag = 0;
    g_pcbLastUpdateTick = OSGetTick();
    g_pcbSyncPhaseTimers[0] = 15.0f;
    g_pcbSyncPhaseTimers[1] = 20.0f;
    g_pcbSyncPhaseStartTime = OSGetTime();
    for (int i = 0; i < 4; ++i) {
        if (i == g_myPcbId - 1) {
            g_pcbOutgoingConns[i] = 0;
            g_pcbIncomingConns[i] = 0;
        } else {
            g_pcbOutgoingConns[i] = (TCPConn *)new TCPConnObject;
            g_pcbIncomingConns[i] = (TCPConn *)new TCPConnObject;
        }
        PCBCheck_InitSlot(&g_pcbLinkSlots[i], i);
    }
    CommBroadcast_ClearTable();
    memset(&g_pcbSyncTable, 0, 0x1C);
    return 1;
}

int PcbComm_Shutdown(void)
{
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    for (i = 0; i < 4; ++i) {
        if (g_pcbLinkSlots[i].primary != 0) TCPConn_Close(g_pcbLinkSlots[i].primary);
        if (g_pcbLinkSlots[i].secondary != 0) TCPConn_Close(g_pcbLinkSlots[i].secondary);
        PcbConn_Close(g_pcbOutgoingConns[i], 1);
        PcbConn_Close(g_pcbIncomingConns[i], 1);
        g_pcbLinkSlots[i].primary = 0;
        g_pcbLinkSlots[i].secondary = 0;
        g_pcbOutgoingConns[i] = 0;
        g_pcbIncomingConns[i] = 0;
    }
    delete g_pcbListener;
    g_pcbListener = 0;
    g_pcbCommEnabled = 0;
    return 1;
}

/* Hands a newly accepted connection to the slot of its cabinet. No symbol. */
static inline void PCBComm_Accept(void)
{
    unsigned char accepted = 0;
    unsigned int address;
    int i;
    if (g_pcbCommEnabled == 0) return;
    if (g_pcbListener == 0) return;
    if (TCPListen_Poll(g_pcbListener, 0) != 1) return;
    address = g_pcbListener->acceptedAddress;
    for (i = 0; i < 4; ++i) {
        if (g_pcbLinkSlots[i].flags.byte.local != 1 && address == PcbIdToIp_GetCached(PCB_FLAGS16_ID(g_pcbLinkSlots[i].flags.value))) {
            if (g_pcbLinkSlots[i].secondary != 0) TCPConn_Close(g_pcbLinkSlots[i].secondary);
            g_pcbLinkSlots[i].secondary = g_pcbIncomingConns[i];
            int socket = PcbListener_TakeAcceptedSocket(g_pcbListener);
            TCPConn_Init(g_pcbLinkSlots[i].secondary, PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half), socket, TCPCONN_RECV);
            accepted = 1;
            break;
        }
    }
    if (accepted) {
        for (int j = 0; j < 4; ++j) {
            if (g_pcbLinkSlots[j].primary != 0) PcbConn_RecycleIfOver(g_pcbLinkSlots[j].primary);
        }
    }
    PCBCheck_StateSet(g_pcbListener);
}

/* Rebuilds the sync table from the four slots. No symbol. */
static inline void PCBComm_UpdateSync(void)
{
    int i;
    for (i = 0; i < 4; ++i) {
        g_pcbSyncTable.scenes[i] = PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word);
        g_pcbSyncTable.roles[i] = g_pcbLinkSlots[i].hdr.bytes.head.role;
        g_pcbSyncPhasePerPcb[i] = 0;
    }
    PCBComm_UpdateSyncPhase1();
    PCBComm_UpdateSyncPhase5();
    for (i = 0; i < 4; ++i) {
        if (g_pcbSyncPhasePerPcb[i] == 0) {
            if (g_pcbSyncTable.scenes[i] < 45) g_pcbSyncTable.timers[i] = 15.0f;
            else g_pcbSyncTable.timers[i] = 20.0f;
        }
    }
    g_pcbSyncTable.ready = 1;
    for (i = 0; i < 4; ++i) {
        if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) != 0 && PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) < 7 && g_pcbLinkSlots[i].hdr.bytes.head.role == 0 && PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == 3) {
            g_pcbSyncTable.ready = 0;
            break;
        }
    }
}

int PCBComm_Process(unsigned char receive, unsigned char send)
{
    if (g_pcbCommEnabled == 0) return 0;
    if (g_pcbLinkError == 1) return 0;
    unsigned char update = 0;
    unsigned int tick = OSGetTick();
    if (g_gameMode == GAMEMODE_VS ||
        (tick - g_pcbLastUpdateTick) / ((*(unsigned int *)0x800000F8 / 4) / 1000) >= 15) {
        update = 1;
        g_pcbLastUpdateTick = tick;
    }
    ScopedTimer timer(38);
    if (update) {
        PCBComm_Accept();
        PCBCheck_ProcessLinks();
        if (g_pcbSyncReady != 0) {
            PCBComm_UpdateSync();
        }
        PCBComm_ComputeSyncState();
        if (send) {
            PCBComm_SendToAllPeers();
            g_pcbEntryPressed = 0;
            g_pcbCreditChanged = 0;
        }
    }
    PCBCheck_RecvLinkData(receive);
    if (update && g_isCommHost == 1) {
        /* The newer snapshot moves down one place (two are kept). */
        for (int n = 0; n < 1; n++) memcpy(&g_pcbHostSnapshots[n], &g_pcbHostSnapshots[n + 1], sizeof(g_pcbHostSnapshots[n]));
    }
    return 1;
}

int DrawLinkErrorOverlay(void)
{
    if (g_pcbLinkError == 0) {
        return 0;
    }
    TextManager tex;
    tex.SetColor(-1);
    tex.SetPos(202.0f, 210.0f);
    if (isEnglishVersion() == 0) {
        tex.SetTexture("係員を呼んでください");
    } else {
        tex.SetTexture("Please call an attendant.");
        tex.SetPos(102.0f, 210.0f);
    }
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, 0);
    tex.SetPos(178.0f, 242.0f);
    if (isEnglishVersion() == 0) {
        tex.SetTexture("通信エラーが発生しました");
    } else {
        tex.SetTexture("   Link error occurred.");
        tex.SetPos(128.0f, 242.0f);
    }
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, 0);
    SpriteHandle_DrawSingleLayer(0);
    return 1;
}

static inline int PcbConn_GetPortCycle(const TCPConn *conn)
{
    return conn->portCycle;
}

static inline int PcbConn_GetCloseCount(const TCPConn *conn)
{
    return conn->closeCount;
}

void DebugOverlay_DumpPcbState(void)
{
    TCPListenState *listener;
    const char *secondaryName;
    int closeCount;
    int portCycle;
    TCPConn *primary;
    TCPConn *secondary;
    int i;
    int pending;
    int r;
    int w;

    if (g_pcbCommEnabled == 0) {
        return;
    }
    listener = g_pcbListener;
    if (listener != 0) {
        OverlayText(1, 0, 1, "S PCB %d : %s (port%d)", g_myPcbId, PcbListener_GetStateName(listener), listener->portCycle);
    }
    for (i = 0; i < 4; i++) {
        r = g_pcbLinkSlots[i].readIndex;
        w = g_pcbLinkSlots[i].writeIndex;
        for (pending = 0; w != r % 64; r++, pending++) {
        }
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            OverlayText(1, 0, i + 2, "C PCB %d : MY      %d : %02d (%2d)", PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                        g_pcbLinkSlots[i].hdr.bytes.head.role, PCB_SLOT_SCENE(&g_pcbLinkSlots[i]), pending);
        } else {
            primary = g_pcbLinkSlots[i].primary;
            if (primary != 0 && (secondary = g_pcbLinkSlots[i].secondary) != 0) {
                closeCount = PcbConn_GetCloseCount(primary);
                portCycle = PcbConn_GetPortCycle(primary);
                secondaryName = PcbConn_GetStateName(secondary);
                OverlayText(1, 0, i + 2, "C PCB %d : %s (P%d:O%d) %s %d:%02d (%02d) E%+04d", PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                            PcbConn_GetStateName(g_pcbLinkSlots[i].primary), portCycle, closeCount,
                            secondaryName, g_pcbLinkSlots[i].hdr.bytes.head.role,
                            PCB_SLOT_SCENE(&g_pcbLinkSlots[i]), pending, secondary->recvRetries);
            } else {
                OverlayText(1, 0, i + 2, "C PCB %d : %s (P%d:O%02d) NO recv socket %d", PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                            PcbConn_GetStateName(primary), primary->portCycle,
                            primary->closeCount, g_pcbLinkSlots[i].secondary);
            }
        }
    }
    OverlayText(1, 0, 7, "ROM READ TIME : %f sec", DVDLoad_GetLastReadSec());
    OverlayText(1, 0, 8, "ROM READ MAX  : %f sec", DVDLoad_GetMaxReadSec());
}

/* Takes the host's course choice (message 4). */
int SyncSlot_ApplyCourseChoice(void) {
    int *entry = (int *)GetCourseSelectEntry(PCB_CHOICE_TRACK(g_pcbHostSnapshots[0].choice.value));
    SetCourseParams(entry[0], entry[1], entry[2], g_pcbHostSnapshots[0].choice.bytes.option);
    g_syncCupId = PCB_CHOICE_TRACK(g_pcbHostSnapshots[0].choice.value);
    return 1;
}

int PcbSync_AlwaysZero_Stub(void)
{
    return 0;
}

bool IsSyncReached(void)
{
    return (signed char)g_pcbHostSnapshots[0].scene == g_currentSceneState;
}

int PcbSync_AllKartsInValidSelectState(void)
{
    unsigned int state;
    int i;

    if (g_localPcbRole != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        state = PCB_SLOT_SCENE(&g_pcbLinkSlots[i]);
        if (state != 0 && state < 7 && g_pcbLinkSlots[i].hdr.bytes.head.role == 0 && state != 3 && state != 5) {
            return 0;
        }
    }
    return 1;
}

int PcbSync_CountJoinedPcbs(void)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (PCB_IS_JOINED(&g_pcbLinkSlots[i], i, g_myPcbId - 1)) {
            n++;
        }
    }
    return n;
}

int PcbSync_CountJoinedPcbsAdvancedKarts(void)
{
    int n = PcbSync_CountJoinedPcbs();
    int i;

    for (i = 0; i < 4; i++) {
        if (PCB_IS_JOINED(&g_pcbLinkSlots[i], i, g_myPcbId - 1) && PCB_SLOT_SCENE(&g_pcbLinkSlots[i]) >= 8) {
            n--;
        }
    }
    return n;
}

int PcbSync_AnyJoinedPcbHasReadyFlagBit1(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (PCB_IS_JOINED(&g_pcbLinkSlots[i], i, g_myPcbId - 1) && g_pcbLinkSlots[i].hdr.bytes.status.pcbHost == 1) {
            return 1;
        }
    }
    return 0;
}

/* role -1: this cabinet's own role. */
int CountPeersWithRole(int role)
{
    int n;
    int i;

    if (role < 0) {
        role = g_localPcbRole;
    }
    if (role == 0) {
        return 1;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable.roles[i] == role) {
            n++;
        }
    }
    return n;
}

int CountPeersInBattleWithRole(int role)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable.scenes[i] == 50 && g_pcbSyncTable.roles[i] == role) {
            n++;
        }
    }
    return n;
}

int PcbSync_CountPeersAtSyncTargetPair_1_or_2(void)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable.roles[i] == 5) {
            if (g_pcbSyncTable.scenes[i] == FLOW_ENTRY_BT) {
                n++;
            }
            if (g_pcbSyncTable.scenes[i] == 50) {
                n++;
            }
        }
    }
    return n;
}

int PcbSync_CountPeersAtSyncTargetPair_0_or_1(void)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable.roles[i] == 5) {
            if (g_pcbSyncTable.scenes[i] == FLOW_ENTRY_BT) {
                n++;
            }
            if (g_pcbSyncTable.scenes[i] == FLOW_FIGURE_BT) {
                n++;
            }
        }
    }
    return n;
}

int PCBComm_PromoteToClientConfirmed(void) {
    SetLocalPcbRole(5);
    return 1;
}

int PcbSync_AnyPeerAtState5(void)
{
    int i;
    int st;

    for (i = 0; i < 4; i++) {
        if (i != g_myPcbId - 1) {
            st = g_pcbSyncTable.roles[i];
            if (st == 5) {
                return st;
            }
        }
    }
    return 0;
}

int PCBComm_ConfirmHostLobby(void)
{
    int scene = g_currentSceneState;
    unsigned char role = g_pcbSyncTable.roles[g_myPcbId - 1];
    if (scene != 8) return 0;
    if (role == 1) return 0;
    if (g_pcbSyncReady == 0 && g_pcbSyncTable.scenes[g_myPcbId - 1] != 8) return 0;
    if (role == 0) {
        SetLocalPcbRole(0);
        g_isCommHost = 0;
    } else {
        SetLocalPcbRole(role);
        if (g_myPcbId == role - 1) g_isCommHost = 1;
        else g_isCommHost = 0;
    }
    return 1;
}

unsigned char PCBComm_ConfirmHostBattle(void)
{
    int scene = g_currentSceneState;
    unsigned char role = g_pcbSyncTable.roles[g_myPcbId - 1];
    if (scene != 50) return 0;
    if (role == 5) return 0;
    if (g_pcbSyncReady == 0 && g_pcbSyncTable.scenes[g_myPcbId - 1] != 50) return 0;
    if (role == 0) {
        SetLocalPcbRole(0);
        g_isCommHost = 0;
    } else {
        SetLocalPcbRole(role);
        if (g_myPcbId == role - 1) g_isCommHost = 1;
        else g_isCommHost = 0;
    }
    return 1;
}

bool PcbSyncTable_MyFlagIsSet(void)
{
    return g_pcbSyncTable.roles[g_myPcbId - 1] != 0;
}

float PcbSyncTable_GetMyValue(void)
{
    return g_pcbSyncTable.timers[g_myPcbId - 1];
}

float PcbSyncTable_LookupValueByState(int state)
{
    int i;
    for (i = 0; i < 4; ++i) {
        if (g_pcbSyncTable.roles[i] == state)
            return g_pcbSyncTable.timers[i];
    }
    return -1.0f;
}

bool PcbSlot_IsReadyByIndex(int index)
{
    if (index < 0 || index >= 4) return false;
    if (g_pcbLinkSlots[index].flags.byte.local == 1) return false;
    if (g_pcbLinkSlots[index].flags.byte.sendUp == 0) return false;
    return g_pcbLinkSlots[index].flags.byte.recvUp;
}

int PcbSlot_GetSceneByIndex(int index)
{
    if (index < 0 || index >= 4) return 0;
    return PCB_HDR_SCENE(g_pcbLinkSlots[index].hdr.word);
}

PcbLinkSlot *PcbSlot_GetByIndex(int index)
{
    if (index < 0 || index >= 4) return 0;
    return &g_pcbLinkSlots[index];
}

/* The host reads and writes entry 0, the clients the entry at g_ringReadIdx. */
CommKartSlot *RingBuffer_GetKartSlot(int kartIdx) {
    if (kartIdx < 0 || kartIdx >= 4) {
        return 0;
    }
    if (g_isCommHost == 1) {
        return &g_ringBufferBase[0].karts[kartIdx];
    }
    return &g_ringBufferBase[g_ringReadIdx].karts[kartIdx];
}

CommRingEntry *RingBuffer_GetEntryHead(void) {
    if (g_isCommHost == 1) {
        return &g_ringBufferBase[0];
    }
    return &g_ringBufferBase[g_ringReadIdx];
}

CommCpuSlot *RingBuffer_GetRankSlot(int kartIdx) {
    if (kartIdx < 0 || kartIdx >= 4) {
        return 0;
    }
    if (g_isCommHost == 1) {
        return &g_ringBufferBase[0].cpus[kartIdx];
    }
    return &g_ringBufferBase[g_ringReadIdx].cpus[kartIdx];
}

static inline void ResetScratchSlot(PcbLinkSlot *slot, int index)
{
    int row;
    if (index < 0 || index >= 4) return;
    if (slot->flags.byte.local == 1) {
        slot->readIndex = 0;
        slot->writeIndex = 2;
    } else {
        slot->readIndex = 0;
        slot->writeIndex = 1;
    }
    for (row = 0; row < 64; ++row) {
        memset(slot->samples[row], 0, sizeof(slot->samples[row]));
    }
}

void PcbSlot_ResetScratchAreas(void)
{
    int index;
    for (index = 0; index < 4; ++index) {
        ResetScratchSlot(&g_pcbLinkSlots[index], index);
    }
}

/* Clears all 64 ring entries and rewinds the indices. */
void CommBroadcast_ClearTable(void)
{
    int i;

    g_ringWriteIdx = 1;
    g_ringReadIdx = 0;
    for (i = 0; i < 0x40; i++) {
        memset(&g_ringBufferBase[i], 0, sizeof(CommRingEntry));
    }
}

void SyncSlot_Reset(void) {
    int i;

    for (i = 0; i < 2; i++) {
        memset(&g_pcbHostSnapshots[i], 0, 0x1c);
    }
}

PcbSyncSnapshot *SyncSlot_GetRecv(void) {
    return &g_pcbHostSnapshots[0];
}

PcbSyncSnapshot *SyncSlot_GetHostSend(void) {
    if (g_isCommHost == 0) return 0;
    if (g_localPcbRole == 0) return 0;
    return &g_pcbHostSnapshots[1];
}

unsigned char *PcbSyncTable_Ptr(void)
{
    return (unsigned char *)&g_pcbSyncTable;
}

int ResetIOPorts(void) {
    int role;
    PcbLinkSlot *port;
    int i;

    if (g_localPcbRole == 0) {
        return 0;
    }
    g_localDisplayContext = (unsigned char *)GetDisplayContext(g_myPcbId - 1);
    role = g_localPcbRole;
    port = g_pcbLinkSlots;
    for (i = 0; i < 4; i++, port++) {
        if (port->hdr.bytes.head.role == role) {
            port->flags.byte.blocks = 0x40; /* resend the whole display context */
        }
    }
    return 1;
}

int PCBComm_PackAndTriggerCardSnapshot(void)
{
    if (g_localPcbRole == 0) return 0;
    card_pack(&g_playerData, g_pcbCardSnapshots[g_myPcbId - 1], 1);
    if (g_isCommHost == 0) {
        PcbLinkSlot *slot = g_pcbLinkSlots;
        int local = g_myPcbId - 1;
        int role = g_localPcbRole;
        int i;
        for (i = 0; i < 4; ++i, ++slot) {
            if (i != local && slot->hdr.bytes.head.role == role && slot->hdr.bytes.head.commHost == 1)
                slot->flags.byte.cardPending = 1;
        }
    }
    return 1;
}

void PCBComm_SetEntryPressed(void) {
    g_pcbEntryPressed = 1;
}

/* Shows the boot check for up to 60 seconds. */
int BootPCBCheck_Init(void) {
    if (g_bootPcbCheckDisplay != 0) {
        return 0;
    }
    if (g_displayContext == 0) {
        g_displayContext = new DisplayContext;
    }
    g_bootPcbCheckDisplay = g_displayContext;
    if (g_displayContext == 0) {
        return 0;
    }
    SetSyncTarget(SYNC_BOOT_PCB_CHECK);
    PCBCheck_StateSet(g_pcbListener);
    g_bootPcbCheckFrames = 0xE10;
    return 1;
}

/* Ends the boot check. The context is deleted only when it is null. */
int BootNotice_CheckEnterCondition(void) {
    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    if (g_displayContext == 0) {
        DisplayContext_Dtor(g_displayContext, 1);
        g_displayContext = 0;
    }
    g_bootPcbCheckDisplay = 0;
    SetSyncTarget(2);
    return 1;
}

int BootPCBCheck_Poll(void)
{
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int n = 0;
    int i;

    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    if (g_bootPcbCheckFrames <= 0) {
        return 0;
    }
    g_bootPcbCheckFrames--;
    for (i = 0; i < 4; i++) {
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            n++;
        } else if (g_pcbLinkSlots[i].flags.byte.sendUp == 1 && g_pcbLinkSlots[i].flags.byte.recvUp == 1) {
            n++;
        }
    }
    if (n == 4) {
        g_bootPcbCheckFrames = 0;
    }
    if (input->IsHeld(0x2000) && input->IsHeld(0x400)) {
        g_bootPcbCheckFrames = 0;
    }
    return 1;
}

int BootPCBCheck_Display(void)
{
    int i;

    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            DrawText(g_bootPcbCheckDisplay, 0x54, (i + 1) * 0x18, 7, 1.0f, "PCB ID : %d OK", i + 1);
        } else if (g_pcbLinkSlots[i].primary != 0 && g_pcbLinkSlots[i].secondary != 0) {
            DrawText(g_bootPcbCheckDisplay, 0x54, (i + 1) * 0x18, 7, 1.0f, "PCB ID : %d OK", i + 1);
        } else {
            DrawText(g_bootPcbCheckDisplay, 0x54, (i + 1) * 0x18, 7, 1.0f, "PCB ID : %d CHECKING...", i + 1);
        }
    }
    DrawText(g_bootPcbCheckDisplay, 0xE, 0x18, 7, 1.0f, "LINK");
    DrawText(g_bootPcbCheckDisplay, 0x24C, 0x18, 7, 1.0f, "%02d", g_bootPcbCheckFrames / 60);
    DisplayContext_Flush(g_bootPcbCheckDisplay);
    return 1;
}

unsigned char CommBroadcast_ScanForMySyncMatch(void)
{
    unsigned char i = 0;

    while (g_ringWriteIdx != (g_ringReadIdx + i) % 64) {
        i++;
    }
    return i;
}

static inline CommRingEntry *CommBroadcast_CurrentEntry(void)
{
    if (g_isCommHost == 1) {
        return g_ringBufferBase;
    }
    return &g_ringBufferBase[g_ringReadIdx];
}

void CommBroadcast_SetKartRankNibble(int kart, int rank)
{
    CommRingEntry *entry = CommBroadcast_CurrentEntry();

    if (kart == 0) {
        ((CommRankNibbles *)entry->rankNibbles)->kart0 = (signed char)rank;
    }
    if (kart == 1) {
        ((CommRankNibbles *)entry->rankNibbles)->kart1 = (signed char)rank;
    }
    if (kart == 2) {
        ((CommRankNibbles *)entry->rankNibbles)->kart2 = (signed char)rank;
    }
    if (kart == 3) {
        ((CommRankNibbles *)entry->rankNibbles)->kart3 = (signed char)rank;
    }
}

int CommBroadcast_GetKartRankNibble(int kart)
{
    CommRingEntry *entry = CommBroadcast_CurrentEntry();

    if (kart == 0) {
        return ((CommRankNibbles *)entry->rankNibbles)->kart0;
    }
    if (kart == 1) {
        return ((CommRankNibbles *)entry->rankNibbles)->kart1;
    }
    if (kart == 2) {
        return ((CommRankNibbles *)entry->rankNibbles)->kart2;
    }
    return ((CommRankNibbles *)entry->rankNibbles)->kart3;
}

void CommBroadcast_SetKartLap(int kart, unsigned char lap)
{
    CommBroadcast_CurrentEntry()->lap[kart] = lap;
}

unsigned char CommBroadcast_GetKartLap(int kart)
{
    return CommBroadcast_CurrentEntry()->lap[kart];
}

int PCBComm_UpdateSyncPhase1(void)
{
    int roleCount = 0;
    int sceneCount = 0;
    int first = -1;
    unsigned char truncate = 0;
    unsigned char reset = 0;
    unsigned char idle;
    int i;

    for (i = 0; i < 4; ++i) {
        if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == 8) ++sceneCount;
        if (g_pcbLinkSlots[i].hdr.bytes.head.role == 1) {
            if (first == -1) first = i;
            g_pcbSyncPhasePerPcb[i] = 1;
            ++roleCount;
            if (g_pcbLinkSlots[i].hdr.bytes.state.entryPressed == 1) {
                g_pcbLinkSlots[i].hdr.bytes.state.entryPressed = 0;
                truncate = 1;
            }
            if (g_pcbLinkSlots[i].hdr.bytes.state.creditChanged == 1) {
                g_pcbLinkSlots[i].hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
        } else {
            if (g_pcbLinkSlots[i].hdr.bytes.state.creditChanged == 1 && g_pcbLinkSlots[i].hdr.bytes.head.role == 0) {
                g_pcbLinkSlots[i].hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
            if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == 6) g_pcbSyncPhasePerPcb[i] = 1;
        }
    }
    if (sceneCount > 0 && roleCount == sceneCount) {
        for (i = 0; i < 4; ++i) {
            if (roleCount >= 2) {
                if (g_pcbLinkSlots[i].hdr.bytes.head.role == 1) g_pcbSyncTable.roles[i] = first + 2;
            } else {
                if (g_pcbLinkSlots[i].hdr.bytes.head.role == 1) g_pcbSyncTable.roles[i] = 0;
            }
        }
    }
    idle = 1;
    if (roleCount > 0) {
        g_pcbSyncPhaseTimers[0] -= 0.016666668f;
        if (truncate) g_pcbSyncPhaseTimers[0] = (int)g_pcbSyncPhaseTimers[0];
        if (reset) g_pcbSyncPhaseTimers[0] = 15.0f;
        for (i = 0; i < 4; ++i) {
            if (g_pcbSyncPhasePerPcb[i] == 1) {
                g_pcbSyncTable.timers[i] = g_pcbSyncPhaseTimers[0];
                idle = 0;
            }
        }
    }
    if (idle) g_pcbSyncPhaseTimers[0] = 15.0f;
    return 1;
}

int PCBComm_UpdateSyncPhase5(void)
{
    int roleCount = 0;
    int sceneCount = 0;
    int first = -1;
    unsigned char truncate = 0;
    unsigned char reset = 0;
    unsigned char idle;
    int i;
    float elapsed = (float)__div2i(OSGetTime() - g_pcbSyncPhaseStartTime,
        (long long)((*(volatile unsigned int *)0x800000F8 >> 2) / 1000));
    elapsed /= 1000.0f;
    if (elapsed <= 1.0f) {
        g_pcbSyncPhaseTimers[1] = -1.0f;
        return 1;
    }
    for (i = 0; i < 4; ++i) {
        if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == 50) ++sceneCount;
        if (g_pcbLinkSlots[i].hdr.bytes.head.role == 5) {
            if (first == -1) first = i;
            g_pcbSyncPhasePerPcb[i] = 5;
            ++roleCount;
            if (g_pcbLinkSlots[i].hdr.bytes.state.entryPressed == 1) {
                g_pcbLinkSlots[i].hdr.bytes.state.entryPressed = 0;
                truncate = 1;
            }
            if (g_pcbLinkSlots[i].hdr.bytes.state.creditChanged == 1) {
                g_pcbLinkSlots[i].hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
        } else {
            if (g_pcbLinkSlots[i].hdr.bytes.state.creditChanged == 1 && g_pcbLinkSlots[i].hdr.bytes.head.role == 5) {
                g_pcbLinkSlots[i].hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
            if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == 48) g_pcbSyncPhasePerPcb[i] = 5;
        }
    }
    if (sceneCount > 0 && roleCount == sceneCount) {
        for (i = 0; i < 4; ++i) {
            if (roleCount >= 2) {
                if (g_pcbLinkSlots[i].hdr.bytes.head.role == 5) g_pcbSyncTable.roles[i] = first + 2;
            } else {
                if (g_pcbLinkSlots[i].hdr.bytes.head.role == 5) g_pcbSyncTable.roles[i] = 0;
            }
        }
        g_pcbSyncPhaseStartTime = OSGetTime();
    }
    idle = 1;
    if (roleCount > 0) {
        g_pcbSyncPhaseTimers[1] -= 0.016666668f;
        if (truncate) g_pcbSyncPhaseTimers[1] = (int)g_pcbSyncPhaseTimers[1];
        if (reset) g_pcbSyncPhaseTimers[1] = 20.0f;
        for (i = 0; i < 4; ++i) {
            if (g_pcbSyncPhasePerPcb[i] == 5) {
                g_pcbSyncTable.timers[i] = g_pcbSyncPhaseTimers[1];
                idle = 0;
            }
        }
    }
    if (idle) g_pcbSyncPhaseTimers[1] = 20.0f;
    return 1;
}

static inline void PCBComm_PeersReady(int role, unsigned char *ready)
{
    int i;
    if (role != 0) {
        unsigned int scene = g_currentSceneState;
        PcbLinkSlot *peer = g_pcbLinkSlots;
        for (i = 0; i < 4; ++i, ++peer)
            if (peer->hdr.bytes.head.role == role &&
                PCB_HDR_SCENE(peer->hdr.word) != scene) *ready = 0;
    }
}

static inline void CountModeVotes(PcbLinkSlot *peer, int *votes, int role)
{
    int i;
    for (i = 0; i < 3; ++i) votes[i] = 0;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.classes.bytes.cc];
}

static inline void CountTrackVotes(PcbLinkSlot *peer, int *votes, int role)
{
    int i;
    for (i = 0; i < 16; ++i) votes[i] = 0;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.round.round];
}

static inline void CountOptionVotes(PcbLinkSlot *peer, int *votes, int role)
{
    int i;
    for (i = 0; i < 2; ++i) votes[i] = 0;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.round.reverse];
}

static inline void SelectRoleCards(PcbLinkSlot *peer, CardRow *card,
                                   CardPointers *cards, int role)
{
    int i;
    for (i = 0; i < 4; ++i, ++peer, ++card) {
        if (peer->hdr.bytes.head.role == role) cards->row[i] = card;
        else cards->row[i] = 0;
    }
}

static inline void MarkUsedCharacters(PcbLinkSlot *peer, unsigned char *used, int role)
{
    int i;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            used[peer->info.display.character] = 1;
}

int PCBComm_ComputeSyncState(void)
{
    int trackVotes[16];
    int modeVotes[3];
    int optionVotes[2];
    unsigned char usedPositions[4];
    int positionCount;
    int characterCount;
    PcbLinkSlot *firstPeer;
    PcbSyncSnapshot *out = SyncSlot_GetHostSend();
    PcbLinkSlot *peer;
    int i, winner, role;
    unsigned char ready;

    if (out == 0) {
        if (g_localPcbRole != 0) return 0;
        out = SyncSlot_GetRecv();
    }
    ready = 1;
    PCBComm_PeersReady(g_localPcbRole, &ready);
    if (ready == 1) out->scene = g_currentSceneState;

    if ((int)out->scene == 12) {
        CountModeVotes(g_pcbLinkSlots, modeVotes, g_localPcbRole);
        winner = 0;
        for (i = 1; i < 3; ++i)
            if (modeVotes[i] > modeVotes[winner]) winner = i;
        out->choice.bytes.mode = winner;
        out->commonItem = -1;
    }
    if ((int)out->scene == 14) {
        out->randomSeed = rand() % 100;
        out->commonItem = -1;
    }
    if ((int)out->scene == 26) {
        int winner = 0;
        CountTrackVotes(g_pcbLinkSlots, trackVotes, g_localPcbRole);
        for (i = 0; i < 16; ++i)
            if (trackVotes[i] > trackVotes[winner]) winner = i;
        PCB_CHOICE_SET_TRACK(out->choice, winner);
    }
    if ((int)out->scene == 26) {
        int winner = 0;
        CountOptionVotes(g_pcbLinkSlots, optionVotes, g_localPcbRole);
        for (i = 0; i < 2; ++i)
            if (optionVotes[i] > optionVotes[winner]) winner = i;
        out->choice.bytes.option = winner;
    }
    if ((int)out->scene == 26 && out->commonItem == -1) {
        CardPointers cards = { 0, 0, 0, 0 };
        unsigned char usedCharacters[CHARA_COUNT];
        CardRow *card = g_pcbCardSnapshots;
        firstPeer = g_pcbLinkSlots;
        peer = firstPeer;
        role = g_localPcbRole;
        SelectRoleCards(peer, card, &cards, role);
        out->commonItem = CardSnapshot_ResolveCommonItems(cards.row);
        positionCount = 0;
        for (i = 0; i < 4; ++i) usedPositions[i] = 0;
        for (; positionCount < 4 - CountPeersWithRole(-1); ++positionCount)
            usedPositions[positionCount] = 1;
        for (i = 0; i < 4; ++i) {
            int peerRole = firstPeer[i].hdr.bytes.head.role;
            if (peerRole == g_localPcbRole) {
                int position;
                do { position = rand() % 4; }
                while (usedPositions[position] != 0);
                usedPositions[position] = 1;
                out->position[i] = position;
            }
        }
        characterCount = 0;
        for (i = 0; i < CHARA_COUNT; ++i) usedCharacters[i] = 0;
        MarkUsedCharacters(firstPeer, usedCharacters, g_localPcbRole);
        do {
            int character = rand() % CHARA_COUNT;
            if (usedCharacters[character] == 0) {
                usedCharacters[character] = 1;
                out->randomCharacter[characterCount++] = character;
            }
        } while (characterCount < 2);
    }
    if (g_pcbSequenceAdvance != 0) ++out->sequence;
    else g_pcbSequenceAdvance = 1;
    return 1;
}

int PCBComm_SendToAllPeers(void)
{
    int scene;
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    PCBComm_BuildBroadcastSlot();
    scene = g_currentSceneState;
    for (i = 0; i < 4; i++) {
        PcbLinkSlot *peer = &g_pcbLinkSlots[i];
        if (peer->primary == 0) continue;
        if (scene != 6 && scene != 7 && scene != 8 &&
            scene != 48 && scene != 49 && scene != 50) {
            if (g_localPcbRole <= 1 || peer->hdr.bytes.head.role != g_localPcbRole) {
                if (peer->flags.byte.received == 0) continue;
            } else {
                if (scene < SYNC_RACE_ENTER || scene > SYNC_RACE_RUN) {
                    if (peer->flags.byte.received == 0) continue;
                }
            }
        }
        if (peer->flags.byte.sendUp != 1) continue;
        PcbConn_TryReceiveAck(peer->primary);
        peer->flags.byte.received = 0;
        if (g_pcbSyncReady == 1)
            TCPConn_EnqueueMessage(peer->primary, 5, sizeof(g_pcbSyncTable), &g_pcbSyncTable);
        if (g_isCommHost == 1 && peer->hdr.bytes.head.role == g_localPcbRole) {
            TCPConn_EnqueueMessage(peer->primary, 1, sizeof(g_pcbBroadcastSlot), &g_pcbBroadcastSlot);
            TCPConn_EnqueueMessage(peer->primary, 2, sizeof(g_ringBufferBase[0]), &g_ringBufferBase[0]);
            TCPConn_EnqueueMessage(peer->primary, 4, sizeof(g_pcbHostSnapshots[1]), &g_pcbHostSnapshots[1]);
        } else {
            TCPConn_EnqueueMessage(peer->primary, 1, sizeof(g_pcbBroadcastSlot), &g_pcbBroadcastSlot);
        }
        if (peer->flags.byte.blocks != 0) {
            int index = peer->flags.byte.blocks - 1;
            g_pcbBlockMessage.index = index;
            memcpy(g_pcbBlockMessage.data, g_localDisplayContext + index * 0x200, 0x200);
            TCPConn_EnqueueMessage(peer->primary, 3, sizeof(g_pcbBlockMessage), &g_pcbBlockMessage);
            peer->flags.byte.blocks = peer->flags.byte.blocks - 1;
        }
        if (peer->flags.byte.cardPending != 0) {
            TCPConn_EnqueueMessage(peer->primary, 6, sizeof(g_pcbCardSnapshots[0]), g_pcbCardSnapshots[g_myPcbId - 1]);
            peer->flags.byte.cardPending = 0;
        }
        TCPConn_PollSend(peer->primary);
    }
    return 1;
}

/* Takes every message waiting on cabinet i's connection. No symbol. */
static inline void PCBCheck_HandleMessages(int i)
{
    unsigned char *payload;
    unsigned short type;
    PcbLinkSlot *slot;
    if (i < 0 || i >= 4) return;
    slot = &g_pcbLinkSlots[i];
    if (slot->secondary == 0) return;
    slot->flags.byte.received = 1;
    do {
        if (TCPConn_PeekRxMessage(slot->secondary, &type, &payload) != 0) {
            if (type == 1) {
                PcbBroadcast *packet = (PcbBroadcast *)payload;
                memcpy(slot, packet, 0x2C);
                memcpy(slot->samples[slot->writeIndex], &packet->steering, 0x28);
                slot->writeIndex = (slot->writeIndex + 1) % 64;
            }
            if (type == 2) {
                memcpy(&g_ringBufferBase[g_ringWriteIdx], payload, 0xDC);
                g_ringWriteIdx = (g_ringWriteIdx + 1) % 64;
            }
            if (type == 3) {
                PcbBlockMessage *packet = (PcbBlockMessage *)payload;
                unsigned char *context = (unsigned char *)GetDisplayContext(i);
                memcpy(context + packet->index * 0x200, packet->data, 0x200);
            }
            if (type == 4) {
                memcpy(&g_pcbHostSnapshots[0], payload, 0x1C);
            }
            if (type == 5) {
                memcpy(&g_pcbSyncTable, payload, 0x1C);
            }
            if (type == 6) {
                memcpy(g_pcbCardSnapshots[i], payload, 0x45);
            }
        }
    } while (TCPConn_ConsumeRxMessage(slot->secondary) == 1);
}

static inline int PCBCheck_NewestSample(int distance, int start)
{
    distance += start;
    return (distance - 1) % 64;
}

int PCBCheck_RecvLinkData(unsigned char advanceRead)
{
    int i;
    if (g_pcbCommEnabled == 0) {
        return 0;
    }
    for (i = 0; i < 4; ++i) {
        PcbLinkSlot *slot = &g_pcbLinkSlots[i];
        if (slot->flags.byte.local == 1) {
            memcpy(slot, &g_pcbBroadcastSlot, 0x2C);
            memcpy(slot->samples[slot->writeIndex], &g_pcbBroadcastSlot.steering, 0x28);
            slot->readIndex = (slot->readIndex + 1) % 64;
            slot->writeIndex = (slot->writeIndex + 1) % 64;
            if (g_isCommHost == 1) {
                memcpy(&g_ringBufferBase[0].karts[i], slot->samples[slot->readIndex], 0x28);
            }
        }
        if (slot->secondary != 0) {
            if ((slot->flags.byte.recvUp = 1) != 0) {
                if (TCPConn_PollRecvComplete(slot->secondary) > 0) {
                    PCBCheck_HandleMessages(i);
                }
                {
                    int next = (slot->readIndex + 1) % 64;
                    if (next != slot->writeIndex) {
                        slot->readIndex = next;
                    }
                }
                if (g_isCommHost == 1) {
                    int cursor;
                    int end;
                    int start;
                    int distance = 0;
                    start = slot->readIndex;
                    cursor = start;
                    end = slot->writeIndex;
                    for (; end != cursor % 64; ++cursor, ++distance) {}
                    if (distance > 3) {
                        slot->readIndex = PCBCheck_NewestSample(distance, start);
                    }
                    memcpy(&g_ringBufferBase[0].karts[i], slot->samples[slot->readIndex], 0x28);
                }
                TCPConn_PollRecv(slot->secondary);
            }
        }
    }
    if (advanceRead != 0 && g_isCommHost == 0) {
        int next = (g_ringReadIdx + 1) % 64;
        if (next != g_ringWriteIdx) {
            g_ringReadIdx = next;
        }
    }
    return 1;
}

/* Closes the link of one cabinet, or of all (-1). No symbol. */
static inline void PCBCheck_ResetLinks(int requested)
{
    int index = 0;
    int count = 4;
    if (requested != -1) { index = requested; count = 1; }
    while (count != 0) {
        PcbLinkSlot *slot = &g_pcbLinkSlots[index];
        if (requested != -1) {
            TCPConn_Reset(slot->primary);
            if (slot->secondary != 0) TCPConn_Close(slot->secondary);
            slot->secondary = 0;
        } else {
            if (slot->primary != 0) TCPConn_Close(slot->primary);
            /* The game closes primary a second time here, not secondary. */
            if (slot->secondary != 0) TCPConn_Close(slot->primary);
            slot->primary = 0;
            slot->secondary = 0;
        }
        slot->flags.byte.recvUp = 0;
        slot->flags.byte.sendUp = 0;
        slot->timeout = 0;
        slot->flags.byte.received = 1;
        PCBCheck_ClearSlotData(slot, index);
        ++index;
        --count;
    }
    PCBCheck_StateSet(g_pcbListener);
}

int PCBCheck_ProcessLinks(void)
{
    int candidate = -1;
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    for (i = 0; i < 4; ++i) {
        PcbLinkSlot *slot = &g_pcbLinkSlots[i];
        unsigned char recover = 0;
        if (slot->primary != 0) {
            if (TCPConn_Poll(slot->primary, 1) == 1) slot->flags.byte.sendUp = 1;
            else slot->flags.byte.sendUp = 0;
            if (slot->primary->state == PCBCONN_CUTTING) recover = 1;
        }
        if (slot->secondary != 0) {
            if (TCPConn_Poll(slot->secondary, 1) == 1) slot->flags.byte.recvUp = 1;
            else slot->flags.byte.recvUp = 0;
            if (slot->secondary->state == PCBCONN_CUTTING) recover = 1;
            slot->timeout = 0;
        } else {
            if (slot->primary != 0 && slot->primary->state == PCBCONN_ACTIVE) {
                if (++slot->timeout > 180) recover = 1;
            } else slot->timeout = 0;
        }
        if (recover == 1) {
            if (g_localPcbRole != 0 && slot->hdr.bytes.head.role == g_localPcbRole) {
                PCBCheck_ResetLinks(-1);
                g_pcbLinkError = 1;
                g_pcbSyncReady = 0;
                return 1;
            } else {
                PCBCheck_ResetLinks(i);
                if (g_flowTitleActive != 0) {
                    PCBCheck_InitSlot(slot, i);
                }
            }
        }
        if (candidate == -1 && slot->flags.byte.sendUp == 1 && slot->flags.byte.recvUp == 1) candidate = i;
    }
    if (candidate == -1 || g_myPcbId - 1 < candidate) g_pcbSyncReady = 1;
    else g_pcbSyncReady = 0;
    return 1;
}

void PCBComm_BuildBroadcastSlot(void)
{
    PcbBroadcast *slot = &g_pcbBroadcastSlot;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    int card = 1;
    int confirmed = 1;
    if (g_playerData.camera == 0) card = 0;
    if (!GetVBlankFlag() || VBlankValue_Get() == 1) confirmed = 0;
    if (g_confirmFlag == 0) confirmed = 0;
    slot->hdr.bytes.head.active = 1;
    slot->hdr.bytes.head.role = g_localPcbRole;
    slot->hdr.bytes.head.commHost = g_isCommHost;
    slot->hdr.bytes.head.flag2 = PCBComm_BuildBroadcastSlot_bss_806D12A0;
    slot->hdr.bytes.state.active = 1;
    slot->hdr.bytes.state.flag5 = g_battleLoadDone;
    PCB_HDR_SET_SCENE(slot->hdr, g_currentSceneState);
    slot->hdr.bytes.state.raceEnded = g_raceEnded;
    slot->hdr.bytes.state.entryPressed = g_pcbEntryPressed;
    slot->hdr.bytes.state.creditChanged = g_pcbCreditChanged;
    slot->hdr.bytes.state.flag0 = clGame_bss_806D12AE;
    slot->hdr.bytes.status.cardUse = g_cardUse;
    slot->hdr.bytes.status.camera = card;
    slot->hdr.bytes.status.confirmed = confirmed;
    slot->hdr.bytes.status.cardRw = g_backupData.cardRwAvailable;
    slot->hdr.bytes.status.flag2 = PCBComm_BuildBroadcastSlot_bss_806D12C4;
    slot->hdr.bytes.status.pcbHost = g_isPcbHost;
    slot->hdr.bytes.status.vsBonus = g_backupData.vsBonus;
    slot->info.display.screen = GetDisplayBufferIndex();
    slot->info.display.character = (unsigned char)g_characterId;
    slot->info.round.round = g_syncCupId;
    slot->info.round.reverse = (unsigned char)g_reverseRoundFlag;
    slot->info.classes.bytes.mode = g_pcbSlotMode;
    slot->info.classes.bytes.cc = g_ccClass;
    slot->info.classes.bytes.allCleared = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass);
    slot->info.classes.bytes.kart = g_kartVariant;
    PCB_CLASS_SET_WINS(slot->info.classes, g_consecutiveWinsTier);
    slot->info.value = PCBComm_BuildBroadcastSlot_bss_806D12A8;
    slot->info.items[0] = g_roundItemChoices[0];
    slot->info.items[1] = g_roundItemChoices[1];
    slot->info.items[2] = g_roundItemChoices[2];
    slot->info.wins = g_playerData.wins;
    slot->info.losses = g_playerData.losses;
    slot->info.title[0] = g_playerData.title;
    slot->info.title[1] = g_playerData.titleParam;
    slot->info.title[2] = g_playerData.titleName;
    for (int i = 0; i < 6; ++i) slot->info.name[i] = g_playerData.name[i];
    slot->steering = QuantizeInput(input->GetSteering());
    slot->accelerator = QuantizeInput(input->GetAccelerator());
    slot->brake = QuantizeInput(input->GetBrake());
    slot->buttons = input->GetPressed(0xE7FF);
    unsigned char count = 0;
    int read = g_ringReadIdx;
    int write = g_ringWriteIdx;
    while ((read + count) % 64 != write) ++count;
    slot->queued = count;
}
}
