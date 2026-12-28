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
#include "game/PCBCheck.h"
#include "game/clFlow.h"
#include "game/types/CourseSelectEntry.h"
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
#include "game/PlayerData_IsUraUnlocked.h"
#include "game/types/PcbListener.h"
#include "game/types/PcbListener.h"
#include "game/types/mem_fns.h"
#include "game/os_time.h"
#include "game/types/operator_new.h"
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
    /* 0x00 */ unsigned char scenes[LINK_PCBS];
    /* 0x04 */ unsigned char roles[LINK_PCBS];
    /* 0x08 */ float timers[LINK_PCBS];
    /* 0x18 */ unsigned char ready;
    /* 0x19 */ unsigned char tail[3];
};
/* Message 3: one block of the display context. */
struct PcbBlockMessage {
    int index;
    unsigned char data[0x200];
};
/* Message 6: a packed player card. */
#include "game/CardReward.h"

struct CardPointers { CardRow *row[LINK_PCBS]; };

#define PCB_IS_JOINED(s, i, self) ((i) == (self) || ((s)->flags.byte.sendUp && (s)->flags.byte.recvUp))

#include "game/types/TextManager.h"
#include "game/TextRenderer_Draw.h"

extern "C" {
int rand(void); /* MSL's; its headers are not on the game's include path */

/* .sbss 0x806D1188..0x806D11D0 */
unsigned int g_pcbLastUpdateTick;      /* OSGetTick of the last PCBComm_Process update */
signed char g_pcbSyncPhasePerPcb[LINK_PCBS];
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

/* TCPConn message types between linked cabinets, named after what they
 * carry. */
enum PcbMessageType {
    PCBMSG_BROADCAST = 1,     /* PcbBroadcast: the cabinet's state and kart samples */
    PCBMSG_RACE_FRAME = 2,    /* CommRingEntry, from the host */
    PCBMSG_DISPLAY_BLOCK = 3, /* PcbBlockMessage: 0x200 bytes of the display context */
    PCBMSG_HOST_SNAPSHOT = 4, /* PcbSyncSnapshot, from the host */
    PCBMSG_SYNC_TABLE = 5,    /* PcbSyncTable */
    PCBMSG_CARD = 6           /* CardRow: the cabinet's card */
};

/* .bss 0x805A5EC0..0x805AC290 */
PcbBlockMessage g_pcbBlockMessage;
PcbBroadcast g_pcbBroadcastSlot;
PcbSyncTable g_pcbSyncTable;
TCPConn *g_pcbOutgoingConns[LINK_PCBS];
TCPConn *g_pcbIncomingConns[LINK_PCBS];
PcbLinkSlot g_pcbLinkSlots[LINK_PCBS];
CardRow g_pcbCardSnapshots[LINK_PCBS];
CommRingEntry g_ringBufferBase[64];
PcbSyncSnapshot g_pcbHostSnapshots[2]; /* [0] received, [1] the host's own */

/* 1: the next built packet takes the next sequence number. Clear until the
 * first packet is taken. */
unsigned char g_pcbSequenceAdvance = 1;

/* Defined below. */
void PCBComm_BuildBroadcastSlot(void);
int PCBCheck_ProcessLinks(void);
int PCBCheck_RecvLinkData(unsigned char advanceRead);
int PCBComm_SendToAllPeers(void);
int PCBComm_ComputeSyncState(void);
int PCBComm_UpdateSyncPhase5(void);
int PCBComm_UpdateSyncPhase1(void);

/* no symbol */
inline void PcbLinkSlot::ClearSlotData(int index) {
    int j;
    if (index >= 0 && index < LINK_PCBS) {
        if (flags.byte.local == 1) {
            readIndex = 0;
            writeIndex = 2;
        } else {
            readIndex = 0;
            writeIndex = 1;
        }
        memset(this, 0, 0x2C);
        for (j = 0; j < 64; ++j) {
            memset(samples[j], 0, 0x28);
        }
    }
}

/* Opens slot i's connection to its cabinet. No symbol. */
inline void PcbLinkSlot::InitSlot(int i) {
    int id;
    if (i < 0 || i >= LINK_PCBS) return;
    id = i + 1;
    PCB_FLAGS_SET_ID(flags, half, id);
    flags.byte.sendUp = 0;
    flags.byte.recvUp = 0;
    timeout = 0;
    flags.byte.blocks = 0;
    flags.byte.cardPending = 0;
    flags.byte.received = 1;
    if (PCB_FLAGS_ID(flags, half) == g_myPcbId) {
        flags.byte.local = 1;
        primary = 0;
        secondary = 0;
    } else {
        flags.byte.local = 0;
        primary = g_pcbOutgoingConns[id - 1];
        secondary = 0;
        primary->Close();
        primary->Init(i + 1, -1, TCPCONN_SEND);
    }
    ClearSlotData(i);
}

/* Starts the link once: this cabinet's id is its cabinet number, a listener
 * and a send and receive connection for each other cabinet, fresh link
 * slots, entry timers and sync table. 0 when it already runs. */
int PCBComm_Init(void)
{
    if (g_pcbCommEnabled == 1) return 0;
    int myId = g_backupData.options.cabinet;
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
    for (int i = 0; i < LINK_PCBS; ++i) {
        if (i == g_myPcbId - 1) {
            g_pcbOutgoingConns[i] = 0;
            g_pcbIncomingConns[i] = 0;
        } else {
            g_pcbOutgoingConns[i] = new TCPConn;
            g_pcbIncomingConns[i] = new TCPConn;
        }
        g_pcbLinkSlots[i].InitSlot(i);
    }
    CommBroadcast_ClearTable();
    memset(&g_pcbSyncTable, 0, 0x1C);
    return 1;
}

/* Closes and frees both connections of every cabinet and the listener;
 * 0 when the link was not started. */
int PcbComm_Shutdown(void)
{
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    for (i = 0; i < LINK_PCBS; ++i) {
        if (g_pcbLinkSlots[i].primary != 0) g_pcbLinkSlots[i].primary->Close();
        if (g_pcbLinkSlots[i].secondary != 0) g_pcbLinkSlots[i].secondary->Close();
        delete g_pcbOutgoingConns[i];
        delete g_pcbIncomingConns[i];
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
    if (g_pcbListener->Poll(0) != 1) return;
    address = g_pcbListener->accepted.addr;
    for (i = 0; i < LINK_PCBS; ++i) {
        if (g_pcbLinkSlots[i].flags.byte.local != 1 && address == PcbIdToIp_GetCached(PCB_FLAGS16_ID(g_pcbLinkSlots[i].flags.value))) {
            if (g_pcbLinkSlots[i].secondary != 0) g_pcbLinkSlots[i].secondary->Close();
            g_pcbLinkSlots[i].secondary = g_pcbIncomingConns[i];
            int socket = g_pcbListener->TakeAcceptedSocket();
            g_pcbLinkSlots[i].secondary->Init(PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half), socket, TCPCONN_RECV);
            accepted = 1;
            break;
        }
    }
    if (accepted) {
        for (int j = 0; j < LINK_PCBS; ++j) {
            if (g_pcbLinkSlots[j].primary != 0) g_pcbLinkSlots[j].primary->RecycleIfOver();
        }
    }
    g_pcbListener->Rearm();
}

/* Rebuilds the sync table from the four slots. No symbol. */
static inline void PCBComm_UpdateSync(void)
{
    int i;
    for (i = 0; i < LINK_PCBS; ++i) {
        g_pcbSyncTable.scenes[i] = PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word);
        g_pcbSyncTable.roles[i] = g_pcbLinkSlots[i].hdr.bytes.head.role;
        g_pcbSyncPhasePerPcb[i] = 0;
    }
    PCBComm_UpdateSyncPhase1();
    PCBComm_UpdateSyncPhase5();
    for (i = 0; i < LINK_PCBS; ++i) {
        if (g_pcbSyncPhasePerPcb[i] == 0) {
            if (g_pcbSyncTable.scenes[i] < SYNC_RACE_EXIT) g_pcbSyncTable.timers[i] = 15.0f;
            else g_pcbSyncTable.timers[i] = 20.0f;
        }
    }
    g_pcbSyncTable.ready = 1;
    for (i = 0; i < LINK_PCBS; ++i) {
        if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) != 0 && PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) < FLOW_ENTRY && g_pcbLinkSlots[i].hdr.bytes.head.role == 0 && PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == 3) {
            g_pcbSyncTable.ready = 0;
            break;
        }
    }
}

/* The link's frame: every frame in a versus race, else at most every
 * 15 ms, it accepts connections, polls the links, runs the sync, fills the
 * sync snapshot and (with send) sends to every cabinet; every frame it
 * takes the others' input. Nothing after a link error. */
int PCBComm_Process(unsigned char receive, unsigned char send)
{
    if (g_pcbCommEnabled == 0) return 0;
    if (g_pcbLinkError == 1) return 0;
    unsigned char update = 0;
    unsigned int tick = OSGetTick();
    if (g_gameMode == GAMEMODE_VS ||
        OSTicksToMilliseconds(tick - g_pcbLastUpdateTick) >= 15) {
        update = 1;
        g_pcbLastUpdateTick = tick;
    }
    ScopedTimer timer(METRIC_NETWORK);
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

/* After a link error: "Please call an attendant" / "Link error occurred"
 * (in Japanese unless the English version). 0 without an error. */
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

/* Debug overlay: the link listener's state; per cabinet its connections,
 * role, step and queued input frames; and the disc read times. */
void DebugOverlay_DumpPcbState(void)
{
    PcbListener *listener;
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
        OverlayText(1, 0, 1, "S PCB %d : %s (port%d)", g_myPcbId, listener->GetStateName(), listener->portCycle);
    }
    for (i = 0; i < LINK_PCBS; i++) {
        r = g_pcbLinkSlots[i].readIndex;
        w = g_pcbLinkSlots[i].writeIndex;
        for (pending = 0; w != r % 64; r++, pending++) {
        }
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            OverlayText(1, 0, i + 2, "C PCB %d : MY      %d : %02d (%2d)", PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                        g_pcbLinkSlots[i].hdr.bytes.head.role, PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word), pending);
        } else {
            primary = g_pcbLinkSlots[i].primary;
            if (primary != 0 && (secondary = g_pcbLinkSlots[i].secondary) != 0) {
                closeCount = PcbConn_GetCloseCount(primary);
                portCycle = PcbConn_GetPortCycle(primary);
                secondaryName = secondary->GetStateName();
                OverlayText(1, 0, i + 2, "C PCB %d : %s (P%d:O%d) %s %d:%02d (%02d) E%+04d", PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                            g_pcbLinkSlots[i].primary->GetStateName(), portCycle, closeCount,
                            secondaryName, g_pcbLinkSlots[i].hdr.bytes.head.role,
                            PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word), pending, secondary->recvRetries);
            } else {
                OverlayText(1, 0, i + 2, "C PCB %d : %s (P%d:O%02d) NO recv socket %d", PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                            primary->GetStateName(), primary->portCycle,
                            primary->closeCount, g_pcbLinkSlots[i].secondary);
            }
        }
    }
    OverlayText(1, 0, 7, "ROM READ TIME : %f sec", DVDLoad_GetLastReadSec());
    OverlayText(1, 0, 8, "ROM READ MAX  : %f sec", DVDLoad_GetMaxReadSec());
}

/* Takes the host's course choice (PCBMSG_HOST_SNAPSHOT). */
int SyncSlot_ApplyCourseChoice(void) {
    CourseSelectEntry *entry = GetCourseSelectEntry(PCB_CHOICE_TRACK(g_pcbHostSnapshots[0].choice.value));
    SetCourseParams(entry->cup, entry->longRound, entry->variant, g_pcbHostSnapshots[0].choice.bytes.reverse);
    g_syncCupId = PCB_CHOICE_TRACK(g_pcbHostSnapshots[0].choice.value);
    return 1;
}

unsigned char PcbSync_AlwaysZero_Stub(void)
{
    return 0;
}

bool IsSyncReached(void)
{
    return (signed char)g_pcbHostSnapshots[0].scene == g_currentSceneState;
}

/* Without a role: 1 unless some cabinet without a role is in a scene
 * before FLOW_ENTRY other than 0, 3 and 5. */
unsigned char PcbSync_AllKartsInValidSelectState(void)
{
    unsigned int state;
    int i;

    if (g_localPcbRole != 0) {
        return 0;
    }
    for (i = 0; i < LINK_PCBS; i++) {
        state = PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word);
        if (state != 0 && state < FLOW_ENTRY && g_pcbLinkSlots[i].hdr.bytes.head.role == 0 && state != 3 && state != 5) {
            return 0;
        }
    }
    return 1;
}

int PcbSync_CountJoinedPcbs(void)
{
    int n = 0;
    int i;

    for (i = 0; i < LINK_PCBS; i++) {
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

    for (i = 0; i < LINK_PCBS; i++) {
        if (PCB_IS_JOINED(&g_pcbLinkSlots[i], i, g_myPcbId - 1) && PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) >= FLOW_ENTRY + 1) {
            n--;
        }
    }
    return n;
}

unsigned char PcbSync_AnyJoinedIsHost(void)
{
    int i;

    for (i = 0; i < LINK_PCBS; i++) {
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
    for (i = 0; i < LINK_PCBS; i++) {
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

    for (i = 0; i < LINK_PCBS; i++) {
        if (g_pcbSyncTable.scenes[i] == FLOW_ENTRY_BT + 1 && g_pcbSyncTable.roles[i] == role) {
            n++;
        }
    }
    return n;
}

/* The cabinets of role 5 at FLOW_ENTRY_BT or in the wait after it. */
int PcbSync_CountConfirmedAtEntryOrBattle(void)
{
    int n = 0;
    int i;

    for (i = 0; i < LINK_PCBS; i++) {
        if (g_pcbSyncTable.roles[i] == 5) {
            if (g_pcbSyncTable.scenes[i] == FLOW_ENTRY_BT) {
                n++;
            }
            if (g_pcbSyncTable.scenes[i] == FLOW_ENTRY_BT + 1) {
                n++;
            }
        }
    }
    return n;
}

/* The cabinets of role 5 at FLOW_ENTRY_BT or FLOW_FIGURE_BT. */
int PcbSync_CountConfirmedAtEntryOrFigure(void)
{
    int n = 0;
    int i;

    for (i = 0; i < LINK_PCBS; i++) {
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

/* 5 when another cabinet has role 5 in the sync table, else 0. */
int PcbSync_AnyPeerConfirmed(void)
{
    int i;
    int st;

    for (i = 0; i < LINK_PCBS; i++) {
        if (i != g_myPcbId - 1) {
            st = g_pcbSyncTable.roles[i];
            if (st == 5) {
                return st;
            }
        }
    }
    return 0;
}

/* Takes over the role; the cabinet whose number is role - 1 is the host. */
static void ApplyRole(unsigned char role)
{
    if (role == 0) {
        SetLocalPcbRole(0);
        g_isCommHost = 0;
    } else {
        SetLocalPcbRole(role);
        if (g_myPcbId == role - 1) g_isCommHost = 1;
        else g_isCommHost = 0;
    }
}

/* In the wait after FLOW_ENTRY: once the sync table gives this cabinet a
 * role other than 1, and the table has seen it in that wait too (or the
 * sync is ready), take the role over. 1 when taken. */
unsigned char PCBComm_ConfirmHostLobby(void)
{
    int scene = g_currentSceneState;
    unsigned char role = g_pcbSyncTable.roles[g_myPcbId - 1];
    if (scene != FLOW_ENTRY + 1) return 0;
    if (role == 1) return 0;
    if (g_pcbSyncReady == 0 && g_pcbSyncTable.scenes[g_myPcbId - 1] != FLOW_ENTRY + 1) return 0;
    ApplyRole(role);
    return 1;
}

/* The same for the linked entry (the wait after FLOW_ENTRY_BT), where the
 * role still to be replaced is 5. */
unsigned char PCBComm_ConfirmHostBattle(void)
{
    int scene = g_currentSceneState;
    unsigned char role = g_pcbSyncTable.roles[g_myPcbId - 1];
    if (scene != FLOW_ENTRY_BT + 1) return 0;
    if (role == 5) return 0;
    if (g_pcbSyncReady == 0 && g_pcbSyncTable.scenes[g_myPcbId - 1] != FLOW_ENTRY_BT + 1) return 0;
    ApplyRole(role);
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
    for (i = 0; i < LINK_PCBS; ++i) {
        if (g_pcbSyncTable.roles[i] == state)
            return g_pcbSyncTable.timers[i];
    }
    return -1.0f;
}

bool PcbSlot_IsReadyByIndex(int index)
{
    if (index < 0 || index >= LINK_PCBS) return false;
    if (g_pcbLinkSlots[index].flags.byte.local == 1) return false;
    if (g_pcbLinkSlots[index].flags.byte.sendUp == 0) return false;
    return g_pcbLinkSlots[index].flags.byte.recvUp;
}

int PcbSlot_GetSceneByIndex(int index)
{
    if (index < 0 || index >= LINK_PCBS) return 0;
    return PCB_HDR_SCENE(g_pcbLinkSlots[index].hdr.word);
}

PcbLinkSlot *PcbSlot_GetByIndex(int index)
{
    if (index < 0 || index >= LINK_PCBS) return 0;
    return &g_pcbLinkSlots[index];
}

/* The host reads and writes entry 0, the clients the entry at g_ringReadIdx. */
CommKartSlot *RingBuffer_GetKartSlot(int kartIdx) {
    if (kartIdx < 0 || kartIdx >= LINK_PCBS) {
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
    if (kartIdx < 0 || kartIdx >= LINK_PCBS) {
        return 0;
    }
    if (g_isCommHost == 1) {
        return &g_ringBufferBase[0].cpus[kartIdx];
    }
    return &g_ringBufferBase[g_ringReadIdx].cpus[kartIdx];
}

/* Clears the slot's 64 sample rows and resets its read and write indexes
 * (write 2 for the local cabinet, 1 for a peer). */
inline void PcbLinkSlot::ResetScratchSlot(int index) {
    int row;
    if (index < 0 || index >= LINK_PCBS) return;
    if (flags.byte.local == 1) {
        readIndex = 0;
        writeIndex = 2;
    } else {
        readIndex = 0;
        writeIndex = 1;
    }
    for (row = 0; row < 64; ++row) {
        memset(samples[row], 0, sizeof(samples[row]));
    }
}

void PcbSlot_ResetScratchAreas(void)
{
    int index;
    for (index = 0; index < LINK_PCBS; ++index) {
        g_pcbLinkSlots[index].ResetScratchSlot(index);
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

/* Marks this cabinet's display context to be sent again in whole to the
 * slots of its role; 0 when not linked. */
int PCBComm_ResendDisplayContext(void) {
    int role;
    PcbLinkSlot *port;
    int i;

    if (g_localPcbRole == 0) {
        return 0;
    }
    g_localDisplayContext = (unsigned char *)GetDisplayContext(g_myPcbId - 1);
    role = g_localPcbRole;
    port = g_pcbLinkSlots;
    for (i = 0; i < LINK_PCBS; i++, port++) {
        if (port->hdr.bytes.head.role == role) {
            port->flags.byte.blocks = 0x40; /* resend the whole display context */
        }
    }
    return 1;
}

/* Packs this player's card data into this cabinet's snapshot slot and, on
 * a cabinet that is not the host, marks the host of its group to be sent
 * it. 0 without a role. */
unsigned char PCBComm_PackAndTriggerCardSnapshot(void)
{
    if (g_localPcbRole == 0) return 0;
    card_pack(&g_playerData, g_pcbCardSnapshots[g_myPcbId - 1], 1);
    if (g_isCommHost == 0) {
        PcbLinkSlot *slot = g_pcbLinkSlots;
        int local = g_myPcbId - 1;
        int role = g_localPcbRole;
        int i;
        for (i = 0; i < LINK_PCBS; ++i, ++slot) {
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
    DisplayContext_Ensure();
    g_bootPcbCheckDisplay = g_displayContext;
    if (g_displayContext == 0) {
        return 0;
    }
    SetSyncTarget(SYNC_BOOT_PCB_CHECK);
    g_pcbListener->Rearm();
    g_bootPcbCheckFrames = 0xE10;
    return 1;
}

/* Ends the boot check. The context is deleted only when it is null. */
int BootPCBCheck_Exit(void) {
    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    if (g_displayContext == 0) {
        delete g_displayContext;
        g_displayContext = 0;
    }
    g_bootPcbCheckDisplay = 0;
    SetSyncTarget(FLOW_TITLE);
    return 1;
}

/* The boot link check's frame: 1 while it goes on, until every cabinet is
 * linked, its time runs out, or ITEM and CANCEL are held together (then
 * 0); 0 at once when the check is not shown. */
unsigned char BootPCBCheck_Poll(void)
{
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    int n = 0;
    int i;

    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    if (g_bootPcbCheckFrames <= 0) {
        return 0;
    }
    g_bootPcbCheckFrames--;
    for (i = 0; i < LINK_PCBS; i++) {
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            n++;
        } else if (g_pcbLinkSlots[i].flags.byte.sendUp == 1 && g_pcbLinkSlots[i].flags.byte.recvUp == 1) {
            n++;
        }
    }
    if (n == LINK_PCBS) {
        g_bootPcbCheckFrames = 0;
    }
    if (input->IsHeld(INPUT_ITEM) && input->IsHeld(INPUT_CANCEL)) {
        g_bootPcbCheckFrames = 0;
    }
    return 1;
}

/* The boot link check's screen: "PCB ID : n OK" or "CHECKING..." for
 * each cabinet and the seconds left. */
int BootPCBCheck_Display(void)
{
    int i;

    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    for (i = 0; i < LINK_PCBS; i++) {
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
    g_bootPcbCheckDisplay->Flush();
    return 1;
}

unsigned char CommBroadcast_PendingCount(void)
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

/* The rank of kart 0 to 3 in the broadcast entry being filled. */
void CommBroadcast_SetKartRankNibble(int kart, int rank)
{
    CommRingEntry *entry = CommBroadcast_CurrentEntry();

    if (kart == 0) {
        entry->rank.kart0 = (signed char)rank;
    }
    if (kart == 1) {
        entry->rank.kart1 = (signed char)rank;
    }
    if (kart == 2) {
        entry->rank.kart2 = (signed char)rank;
    }
    if (kart == 3) {
        entry->rank.kart3 = (signed char)rank;
    }
}

/* Reads it back (any kart past 2 reads kart 3). */
int CommBroadcast_GetKartRankNibble(int kart)
{
    CommRingEntry *entry = CommBroadcast_CurrentEntry();

    if (kart == 0) {
        return entry->rank.kart0;
    }
    if (kart == 1) {
        return entry->rank.kart1;
    }
    if (kart == 2) {
        return entry->rank.kart2;
    }
    return entry->rank.kart3;
}

void CommBroadcast_SetKartLap(int kart, signed char lap)
{
    CommBroadcast_CurrentEntry()->lap[kart] = lap;
}

unsigned char CommBroadcast_GetKartLap(int kart)
{
    return CommBroadcast_CurrentEntry()->lap[kart];
}

/* The entry wait of the cabinets with role 1: counts down the shared
 * 15-second entry timer (g_pcbSyncPhaseTimers[0]) into the sync table of
 * each of them, cut to whole seconds when one presses entry and restarted
 * when a credit changes. Once all of them wait at FLOW_ENTRY + 1 it puts
 * them in one group (roles = first cabinet + 2), or in none (0) when only
 * one cabinet entered. */
int PCBComm_UpdateSyncPhase1(void)
{
    int roleCount = 0;
    int sceneCount = 0;
    int first = -1;
    unsigned char truncate = 0;
    unsigned char reset = 0;
    unsigned char idle;
    int i;

    for (i = 0; i < LINK_PCBS; ++i) {
        if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == FLOW_ENTRY + 1) ++sceneCount;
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
            if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == FLOW_FIGURE) g_pcbSyncPhasePerPcb[i] = 1;
        }
    }
    if (sceneCount > 0 && roleCount == sceneCount) {
        for (i = 0; i < LINK_PCBS; ++i) {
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

/* PCBComm_UpdateSyncPhase1 for the cabinets with role 5 (the linked
 * entry, FLOW_ENTRY_BT): a 20-second timer (g_pcbSyncPhaseTimers[1]),
 * which starts a second after the last group was formed. */
int PCBComm_UpdateSyncPhase5(void)
{
    int roleCount = 0;
    int sceneCount = 0;
    int first = -1;
    unsigned char truncate = 0;
    unsigned char reset = 0;
    unsigned char idle;
    int i;
    float elapsed = (float)OSTicksToMilliseconds(OSGetTime() - g_pcbSyncPhaseStartTime);
    elapsed /= 1000.0f;
    if (elapsed <= 1.0f) {
        g_pcbSyncPhaseTimers[1] = -1.0f;
        return 1;
    }
    for (i = 0; i < LINK_PCBS; ++i) {
        if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == FLOW_ENTRY_BT + 1) ++sceneCount;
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
            if (PCB_HDR_SCENE(g_pcbLinkSlots[i].hdr.word) == FLOW_FIGURE_BT) g_pcbSyncPhasePerPcb[i] = 5;
        }
    }
    if (sceneCount > 0 && roleCount == sceneCount) {
        for (i = 0; i < LINK_PCBS; ++i) {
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
        for (i = 0; i < LINK_PCBS; ++i) {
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
        for (i = 0; i < LINK_PCBS; ++i, ++peer)
            if (peer->hdr.bytes.head.role == role &&
                PCB_HDR_SCENE(peer->hdr.word) != scene) *ready = 0;
    }
}

static inline void CountClassVotes(PcbLinkSlot *peer, int *votes, int role)
{
    int i;
    for (i = 0; i < 3; ++i) votes[i] = 0;
    for (i = 0; i < LINK_PCBS; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.classes.bytes.cc];
}

static inline void CountTrackVotes(PcbLinkSlot *peer, int *votes, int role)
{
    int i;
    for (i = 0; i < 16; ++i) votes[i] = 0;
    for (i = 0; i < LINK_PCBS; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.round.round];
}

static inline void CountReverseVotes(PcbLinkSlot *peer, int *votes, int role)
{
    int i;
    for (i = 0; i < 2; ++i) votes[i] = 0;
    for (i = 0; i < LINK_PCBS; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.round.reverse];
}

static inline void SelectRoleCards(PcbLinkSlot *peer, CardRow *card,
                                   CardPointers *cards, int role)
{
    int i;
    for (i = 0; i < LINK_PCBS; ++i, ++peer, ++card) {
        if (peer->hdr.bytes.head.role == role) cards->row[i] = card;
        else cards->row[i] = 0;
    }
}

static inline void MarkUsedCharacters(PcbLinkSlot *peer, unsigned char *used, int role)
{
    int i;
    for (i = 0; i < LINK_PCBS; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            used[peer->info.display.character] = 1;
}

/* The host's (or, with role 0 and no host slot, the local) sync snapshot
 * for the step the linked cabinets are at, once all peers are ready: after
 * the class select the class most voted for, after the character select a
 * random seed, after the VS course select the course and reverse votes,
 * the common item of the players' cards, a random start position for each
 * cabinet of this role and two characters nobody chose. 0 when there is no
 * snapshot to fill. */
int PCBComm_ComputeSyncState(void)
{
    int trackVotes[16];
    int classVotes[3];
    int reverseVotes[2];
    unsigned char usedPositions[LINK_PCBS];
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

    if ((int)out->scene == FLOW_CLASS + 1) {
        CountClassVotes(g_pcbLinkSlots, classVotes, g_localPcbRole);
        winner = 0;
        for (i = 1; i < 3; ++i)
            if (classVotes[i] > classVotes[winner]) winner = i;
        out->choice.bytes.cc = winner;
        out->commonItem = -1;
    }
    if ((int)out->scene == FLOW_CHARA + 1) {
        out->randomSeed = rand() % 100;
        out->commonItem = -1;
    }
    if ((int)out->scene == FLOW_COURSE_BT + 1) {
        int winner = 0;
        CountTrackVotes(g_pcbLinkSlots, trackVotes, g_localPcbRole);
        for (i = 0; i < 16; ++i)
            if (trackVotes[i] > trackVotes[winner]) winner = i;
        PCB_CHOICE_SET_TRACK(out->choice, winner);
    }
    if ((int)out->scene == FLOW_COURSE_BT + 1) {
        int winner = 0;
        CountReverseVotes(g_pcbLinkSlots, reverseVotes, g_localPcbRole);
        for (i = 0; i < 2; ++i)
            if (reverseVotes[i] > reverseVotes[winner]) winner = i;
        out->choice.bytes.reverse = winner;
    }
    if ((int)out->scene == FLOW_COURSE_BT + 1 && out->commonItem == -1) {
        CardPointers cards = { 0, 0, 0, 0 };
        unsigned char usedCharacters[CHARA_COUNT];
        CardRow *card = g_pcbCardSnapshots;
        firstPeer = g_pcbLinkSlots;
        peer = firstPeer;
        role = g_localPcbRole;
        SelectRoleCards(peer, card, &cards, role);
        out->commonItem = CardSnapshot_ResolveCommonItems(cards.row);
        positionCount = 0;
        for (i = 0; i < LINK_PCBS; ++i) usedPositions[i] = 0;
        for (; positionCount < LINK_PCBS - CountPeersWithRole(-1); ++positionCount)
            usedPositions[positionCount] = 1;
        for (i = 0; i < LINK_PCBS; ++i) {
            int peerRole = firstPeer[i].hdr.bytes.head.role;
            if (peerRole == g_localPcbRole) {
                int position;
                do { position = rand() % LINK_PCBS; }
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

/* Builds this frame's broadcast and queues the messages for every linked
 * cabinet whose send connection is up: the sync table, the broadcast (the
 * host adds the race frame and its snapshot for the cabinets of its role),
 * one waiting display block and a waiting card record. Outside the entry
 * steps it waits for the peer's last message first, except during the
 * race for the cabinets it plays with. */
int PCBComm_SendToAllPeers(void)
{
    int scene;
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    PCBComm_BuildBroadcastSlot();
    scene = g_currentSceneState;
    for (i = 0; i < LINK_PCBS; i++) {
        PcbLinkSlot *peer = &g_pcbLinkSlots[i];
        if (peer->primary == 0) continue;
        if (scene != FLOW_FIGURE && scene != FLOW_ENTRY && scene != FLOW_ENTRY + 1 &&
            scene != FLOW_FIGURE_BT && scene != FLOW_ENTRY_BT && scene != FLOW_ENTRY_BT + 1) {
            if (g_localPcbRole <= 1 || peer->hdr.bytes.head.role != g_localPcbRole) {
                if (peer->flags.byte.received == 0) continue;
            } else {
                if (scene < SYNC_RACE_ENTER || scene > SYNC_RACE_RUN) {
                    if (peer->flags.byte.received == 0) continue;
                }
            }
        }
        if (peer->flags.byte.sendUp != 1) continue;
        peer->primary->TryReceiveAck();
        peer->flags.byte.received = 0;
        if (g_pcbSyncReady == 1)
            peer->primary->EnqueueMessage(PCBMSG_SYNC_TABLE, sizeof(g_pcbSyncTable), &g_pcbSyncTable);
        if (g_isCommHost == 1 && peer->hdr.bytes.head.role == g_localPcbRole) {
            peer->primary->EnqueueMessage(PCBMSG_BROADCAST, sizeof(g_pcbBroadcastSlot), &g_pcbBroadcastSlot);
            peer->primary->EnqueueMessage(PCBMSG_RACE_FRAME, sizeof(g_ringBufferBase[0]), &g_ringBufferBase[0]);
            peer->primary->EnqueueMessage(PCBMSG_HOST_SNAPSHOT, sizeof(g_pcbHostSnapshots[1]), &g_pcbHostSnapshots[1]);
        } else {
            peer->primary->EnqueueMessage(PCBMSG_BROADCAST, sizeof(g_pcbBroadcastSlot), &g_pcbBroadcastSlot);
        }
        if (peer->flags.byte.blocks != 0) {
            int index = peer->flags.byte.blocks - 1;
            g_pcbBlockMessage.index = index;
            memcpy(g_pcbBlockMessage.data, g_localDisplayContext + index * 0x200, 0x200);
            peer->primary->EnqueueMessage(PCBMSG_DISPLAY_BLOCK, sizeof(g_pcbBlockMessage), &g_pcbBlockMessage);
            peer->flags.byte.blocks--;
        }
        if (peer->flags.byte.cardPending != 0) {
            peer->primary->EnqueueMessage(PCBMSG_CARD, sizeof(g_pcbCardSnapshots[0]), g_pcbCardSnapshots[g_myPcbId - 1]);
            peer->flags.byte.cardPending = 0;
        }
        peer->primary->PollSend();
    }
    return 1;
}

/* Takes every message waiting on cabinet i's connection. No symbol. */
static inline void PCBCheck_HandleMessages(int i)
{
    unsigned char *payload;
    unsigned short type;
    PcbLinkSlot *slot;
    if (i < 0 || i >= LINK_PCBS) return;
    slot = &g_pcbLinkSlots[i];
    if (slot->secondary == 0) return;
    slot->flags.byte.received = 1;
    do {
        if (slot->secondary->PeekRxMessage(&type, &payload) != 0) {
            if (type == PCBMSG_BROADCAST) {
                PcbBroadcast *packet = (PcbBroadcast *)payload;
                memcpy(slot, packet, 0x2C);
                memcpy(slot->samples[slot->writeIndex], &packet->steering, 0x28);
                slot->writeIndex = (slot->writeIndex + 1) % 64;
            }
            if (type == PCBMSG_RACE_FRAME) {
                memcpy(&g_ringBufferBase[g_ringWriteIdx], payload, 0xDC);
                g_ringWriteIdx = (g_ringWriteIdx + 1) % 64;
            }
            if (type == PCBMSG_DISPLAY_BLOCK) {
                PcbBlockMessage *packet = (PcbBlockMessage *)payload;
                unsigned char *context = (unsigned char *)GetDisplayContext(i);
                memcpy(context + packet->index * 0x200, packet->data, 0x200);
            }
            if (type == PCBMSG_HOST_SNAPSHOT) {
                memcpy(&g_pcbHostSnapshots[0], payload, 0x1C);
            }
            if (type == PCBMSG_SYNC_TABLE) {
                memcpy(&g_pcbSyncTable, payload, 0x1C);
            }
            if (type == PCBMSG_CARD) {
                memcpy(g_pcbCardSnapshots[i], payload, 0x45);
            }
        }
    } while (slot->secondary->ConsumeRxMessage() == 1);
}

static inline int PCBCheck_NewestSample(int distance, int start)
{
    distance += start;
    return (distance - 1) % 64;
}

/* Takes this frame's input of every linked cabinet: the local one's own
 * broadcast, the others' messages from their connections. The host copies
 * each cabinet's newest input into the race frame (g_ringBufferBase[0]),
 * skipping ahead when more than 3 frames are queued. With advanceRead the
 * others step their read index of the race frames. */
int PCBCheck_RecvLinkData(unsigned char advanceRead)
{
    int i;
    if (g_pcbCommEnabled == 0) {
        return 0;
    }
    for (i = 0; i < LINK_PCBS; ++i) {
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
                if (slot->secondary->PollRecvComplete() > 0) {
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
                slot->secondary->PollRecv();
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
    int count = LINK_PCBS;
    if (requested != -1) { index = requested; count = 1; }
    while (count != 0) {
        PcbLinkSlot *slot = &g_pcbLinkSlots[index];
        if (requested != -1) {
            slot->primary->Reset();
            if (slot->secondary != 0) slot->secondary->Close();
            slot->secondary = 0;
        } else {
            if (slot->primary != 0) slot->primary->Close();
            /* The game closes primary a second time here, not secondary. */
            if (slot->secondary != 0) slot->primary->Close();
            slot->primary = 0;
            slot->secondary = 0;
        }
        slot->flags.byte.recvUp = 0;
        slot->flags.byte.sendUp = 0;
        slot->timeout = 0;
        slot->flags.byte.received = 1;
        slot->ClearSlotData(index);
        ++index;
        --count;
    }
    g_pcbListener->Rearm();
}

/* Polls both connections of every cabinet. A connection being cut, or no
 * receive connection for 3 seconds while sending works, resets the link:
 * all links with a link error when the cabinet plays with this one, else
 * only its own. This cabinet sends the sync table (g_pcbSyncReady) when no
 * linked cabinet before it in id order has both connections up. */
int PCBCheck_ProcessLinks(void)
{
    int candidate = -1;
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    for (i = 0; i < LINK_PCBS; ++i) {
        PcbLinkSlot *slot = &g_pcbLinkSlots[i];
        unsigned char recover = 0;
        if (slot->primary != 0) {
            if (slot->primary->Poll(1) == 1) slot->flags.byte.sendUp = 1;
            else slot->flags.byte.sendUp = 0;
            if (slot->primary->state == PCBCONN_CUTTING) recover = 1;
        }
        if (slot->secondary != 0) {
            if (slot->secondary->Poll(1) == 1) slot->flags.byte.recvUp = 1;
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
                    slot->InitSlot(i);
                }
            }
        }
        if (candidate == -1 && slot->flags.byte.sendUp == 1 && slot->flags.byte.recvUp == 1) candidate = i;
    }
    if (candidate == -1 || g_myPcbId - 1 < candidate) g_pcbSyncReady = 1;
    else g_pcbSyncReady = 0;
    return 1;
}

/* Fills this cabinet's broadcast to the others (g_pcbBroadcastSlot): its
 * role and step, the player's choices (character, course, class, kart,
 * items) and card record (wins, title, name), this frame's wheel, pedals
 * and buttons, and how many of its input frames are queued. */
void PCBComm_BuildBroadcastSlot(void)
{
    PcbBroadcast *slot = &g_pcbBroadcastSlot;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    int camera = 1;
    int confirmed = 1;
    if (g_playerData.camera == 0) camera = 0;
    if (!CameraAvailable_Get() || CameraOff_Get() == 1) confirmed = 0;
    if (g_confirmFlag == 0) confirmed = 0;
    slot->hdr.bytes.head.active = 1;
    slot->hdr.bytes.head.role = g_localPcbRole;
    slot->hdr.bytes.head.commHost = g_isCommHost;
    slot->hdr.bytes.head.flag2 = g_pcbSendHeadFlag2;
    slot->hdr.bytes.state.active = 1;
    slot->hdr.bytes.state.flag5 = g_battleLoadDone;
    PCB_HDR_SET_SCENE(slot->hdr, g_currentSceneState);
    slot->hdr.bytes.state.raceEnded = g_raceEnded;
    slot->hdr.bytes.state.entryPressed = g_pcbEntryPressed;
    slot->hdr.bytes.state.creditChanged = g_pcbCreditChanged;
    slot->hdr.bytes.state.flag0 = g_pcbSendStateFlag0;
    slot->hdr.bytes.status.cardUse = g_cardUse;
    slot->hdr.bytes.status.camera = camera;
    slot->hdr.bytes.status.confirmed = confirmed;
    slot->hdr.bytes.status.cardRw = g_backupData.options.cardRwAvailable;
    slot->hdr.bytes.status.flag2 = g_pcbSendStatusFlag2;
    slot->hdr.bytes.status.pcbHost = g_isPcbHost;
    slot->hdr.bytes.status.vsBonus = g_backupData.options.vsBonus;
    slot->info.display.screen = GetDisplayBufferIndex();
    slot->info.display.character = (unsigned char)g_characterId;
    slot->info.round.round = g_syncCupId;
    slot->info.round.reverse = (unsigned char)g_reverseRoundFlag;
    slot->info.classes.bytes.mode = g_pcbSlotMode;
    slot->info.classes.bytes.cc = g_ccClass;
    slot->info.classes.bytes.allCleared = PlayerData_IsUraUnlocked(&g_playerData, g_ccClass);
    slot->info.classes.bytes.kart = g_kartVariant;
    PCB_CLASS_SET_WINS(slot->info.classes, g_consecutiveWinsTier);
    slot->info.value = g_pcbSendInfoValue;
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
