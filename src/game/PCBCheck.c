#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
#include "game/types/pcb_link.h"
#include "game/types/bitfields.h"
struct BroadcastInput {
    virtual ~BroadcastInput();
    virtual void Update();
    virtual float Steering();
    virtual float DefaultFloat();
    virtual float Accelerator();
    virtual float Brake();
    virtual int IsPressed(unsigned int);
    virtual int IsHeld(unsigned int);
    virtual unsigned int PressedMasked(unsigned int);
};
struct HeaderByte {
    BITFIELDS5(unsigned char active:1, unsigned char role:3, unsigned char host:1, unsigned char flag2:1, unsigned char low:2)
};
struct StateByte {
    BITFIELDS8(unsigned char sceneLow:1, unsigned char raceEnded:1, unsigned char flag5:1, unsigned char unused4:1, unsigned char active:1, unsigned char entryPressed:1, unsigned char creditChanged:1, unsigned char flag0:1)
};
struct StatusByte {
    BITFIELDS8(unsigned char flag7:1, unsigned char card:1, unsigned char confirmed:1, unsigned char display:1, unsigned char unused3:1, unsigned char flag2:1, unsigned char host:1, unsigned char displayLow:1)
};
union BroadcastHeader {
    struct { HeaderByte first; unsigned char second; StateByte state; StatusByte status; } bytes;
    struct { BITFIELDS3(unsigned int upper:9, unsigned int scene:8, unsigned int lower:15) } word;
};
struct DisplayByte { BITFIELDS2(unsigned char character:4, unsigned char buffer:4) };
struct RoundByte { BITFIELDS2(unsigned char round:7, unsigned char reverse:1) };
struct ClassByte { BITFIELDS5(unsigned char mode:2, unsigned char cc:2, unsigned char allCleared:1, unsigned char kart:2, unsigned char low:1) };
union ClassHeader {
    struct { ClassByte first; unsigned char second; } bytes;
    struct { BITFIELDS3(unsigned short upper:7, unsigned short wins:4, unsigned short low:5) } half;
};
struct BroadcastSlot {
    BroadcastHeader header;
    DisplayByte display;
    RoundByte round;
    ClassHeader classes;
    unsigned char pad8[4];
    float value;
    unsigned short counters[3];
    unsigned short name[6];
    unsigned short score0, score1;
    unsigned char titles[3];
    unsigned char pad29[3];
    float steering, accelerator, brake;
    unsigned int buttons;
    unsigned char pad3C[0x12];
    unsigned char queued;
    unsigned char tail[5];
};
#include "game/types/PlayerData.h"
extern "C" {
extern BroadcastSlot PCBComm_BuildBroadcastSlot_bss_805A60C4;
extern PlayerData g_playerData;
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern unsigned char g_confirmFlag, g_isCommHost, PCBComm_BuildBroadcastSlot_bss_806D12A0, g_cardUse;
extern unsigned char g_raceEnded, PCBComm_BuildBroadcastSlot_bss_806D12C4, lbl_806D12AE, g_isPcbHost;
extern unsigned char g_roundItemChoices[3];
extern int g_localPcbRole, lbl_806D129C, g_currentSceneState;
extern unsigned int g_pcbEntryPressed, g_pcbCreditChanged, g_syncCupId;
extern int lbl_806D12BC;
extern int g_reverseRoundFlag, g_characterId, g_ccClass, g_kartVariant;
extern int g_consecutiveWinsTier, g_ringReadIdx, g_ringWriteIdx;
extern float PCBComm_BuildBroadcastSlot_bss_806D12A8;
extern float lbl_806D3148;
extern BroadcastInput** GetInputManager(void);
extern BroadcastInput* InputMgr_GetPlayer(BroadcastInput**, unsigned int);
extern unsigned char GetVBlankFlag(void), VBlankValue_Get(void);
extern int GetDisplayBufferIndex(void);
extern int PlayerData_AllCupsCleared3rd(PlayerData *, int);

static inline float QuantizeBroadcastInput(float value)
{
    return (float)(int)(lbl_806D3148 * value) / lbl_806D3148;
}

void PCBComm_BuildBroadcastSlot(void)
{
    BroadcastSlot* slot = &PCBComm_BuildBroadcastSlot_bss_805A60C4;
    BroadcastInput* input = InputMgr_GetPlayer(GetInputManager(), 0);
    int card = 1;
    int confirmed = 1;
    if (g_playerData.camera == 0) card = 0;
    if (!GetVBlankFlag() || VBlankValue_Get() == 1) confirmed = 0;
    if (g_confirmFlag == 0) confirmed = 0;
    slot->header.bytes.first.active = 1;
    slot->header.bytes.first.role = g_localPcbRole;
    slot->header.bytes.first.host = g_isCommHost;
    slot->header.bytes.first.flag2 = PCBComm_BuildBroadcastSlot_bss_806D12A0;
    slot->header.bytes.state.active = 1;
    slot->header.bytes.state.flag5 = lbl_806D129C;
    PCB_HDR_SET_SCENE(slot->header, g_currentSceneState);
    slot->header.bytes.state.raceEnded = g_raceEnded;
    slot->header.bytes.state.entryPressed = g_pcbEntryPressed;
    slot->header.bytes.state.creditChanged = g_pcbCreditChanged;
    slot->header.bytes.state.flag0 = lbl_806D12AE;
    slot->header.bytes.status.flag7 = g_cardUse;
    slot->header.bytes.status.card = card;
    slot->header.bytes.status.confirmed = confirmed;
    slot->header.bytes.status.display = g_backupData.cardRwAvailable;
    slot->header.bytes.status.flag2 = PCBComm_BuildBroadcastSlot_bss_806D12C4;
    slot->header.bytes.status.host = g_isPcbHost;
    slot->header.bytes.status.displayLow = g_backupData.vsBonus;
    slot->display.buffer = GetDisplayBufferIndex();
    slot->display.character = (unsigned char)g_characterId;
    slot->round.round = g_syncCupId;
    slot->round.reverse = (unsigned char)g_reverseRoundFlag;
    slot->classes.bytes.first.mode = lbl_806D12BC;
    slot->classes.bytes.first.cc = g_ccClass;
    slot->classes.bytes.first.allCleared = PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass);
    slot->classes.bytes.first.kart = g_kartVariant;
    PCB_CLASS_SET_WINS(slot->classes, g_consecutiveWinsTier);
    slot->value = PCBComm_BuildBroadcastSlot_bss_806D12A8;
    slot->counters[0] = g_roundItemChoices[0];
    slot->counters[1] = g_roundItemChoices[1];
    slot->counters[2] = g_roundItemChoices[2];
    slot->score0 = g_playerData.wins;
    slot->score1 = g_playerData.losses;
    slot->titles[0] = g_playerData.title;
    slot->titles[1] = g_playerData.titleParam;
    slot->titles[2] = g_playerData.titleName;
    for (int i = 0; i < 6; ++i) slot->name[i] = g_playerData.name[i];
    slot->steering = QuantizeBroadcastInput(input->Steering());
    slot->accelerator = QuantizeBroadcastInput(input->Accelerator());
    slot->brake = QuantizeBroadcastInput(input->Brake());
    slot->buttons = input->PressedMasked(0xE7FF);
    unsigned char count = 0;
    int read = g_ringReadIdx;
    int write = g_ringWriteIdx;
    while ((read + count) % 64 != write) ++count;
    slot->queued = count;
}
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma push
#pragma use_lmw_stmw on
/* Observed link-slot storage only; no foreign data is owned by this TU. */
#include "game/types/PcbLinkSlot.h"
extern TCPConn* g_pcbOutgoingConns[];
extern unsigned char g_pcbCommEnabled, g_pcbLinkError, g_pcbSyncReady, g_flowTitleActive;
extern int g_localPcbRole, g_myPcbId;
struct PcbListenerView;
extern struct PcbListenerView *g_pcbListener;
extern unsigned char TCPConn_Poll(TCPConn*, unsigned char);
extern void TCPConn_Close(TCPConn*);
extern int TCPConn_Reset(TCPConn*);
extern void TCPConn_Init(TCPConn*, int, int, unsigned int);
extern int PCBCheck_StateSet(void*);
extern void* memset(void*, int, unsigned long);

static inline void PCBCheck_ClearSlotData(PcbLinkSlot* slot, int index)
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

static inline void PCBCheck_ResetAll(PcbLinkSlot* base)
{
    int index = 0;
    int count = 4;
    do {
        if (base->primary != 0) TCPConn_Close(base->primary);
        /* Preserve the shipped second close of primary, not secondary. */
        if (base->secondary != 0) TCPConn_Close(base->primary);
        base->primary = 0;
        base->secondary = 0;
        base->flags.byte.recvUp = 0;
        base->flags.byte.sendUp = 0;
        base->timeout = 0;
        base->flags.byte.received = 1;
        PCBCheck_ClearSlotData(base, index);
        ++index;
        ++base;
    } while (--count != 0);
}

static inline void PCBCheck_ResetLinks(int requested)
{
    PcbLinkSlot* reset;
    unsigned int index = 0;
    int count = 4;
    if (requested != -1) { index = requested; count = 1; }
    while (count != 0) {
        reset = &g_pcbLinkSlots[index];
        if (requested != -1) {
            TCPConn_Reset(reset->primary);
            if (reset->secondary != 0) TCPConn_Close(reset->secondary);
            reset->secondary = 0;
        } else {
            if (reset->primary != 0) TCPConn_Close(reset->primary);
            if (reset->secondary != 0) TCPConn_Close(reset->primary);
            reset->primary = 0;
            reset->secondary = 0;
        }
        reset->flags.byte.recvUp = 0;
        reset->flags.byte.sendUp = 0;
        reset->timeout = 0;
        reset->flags.byte.received = 1;
        PCBCheck_ClearSlotData(reset, index);
        ++index;
        --count;
    }
    PCBCheck_StateSet(g_pcbListener);
}

static inline void PCBCheck_InitSlot(PcbLinkSlot* slot, int i)
{
    int id = i + 1;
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
        TCPConn_Init(slot->primary, i + 1, -1, 0);
    }
    PCBCheck_ClearSlotData(slot, i);
}

/* fakematch (leversweep dead-def-split): the dead `base = 0;` kept alive by
 * opt_dead_assignments off splits base's live range and fixes the saved
 * register numbering.
 * natural: no dead def and no pragma (base is only assigned after the
 * g_pcbCommEnabled check). */
#pragma push
#pragma opt_dead_assignments off
int PCBCheck_ProcessLinks(void)
{
    PcbLinkSlot* slot;
    PcbLinkSlot* base;
    int candidate = -1;
    int i;
    base = 0;
    if (g_pcbCommEnabled == 0) return 0;
    base = g_pcbLinkSlots;
    for (i = 0; i < 4; ++i) {
        unsigned char recover;
        slot = &base[i];
        recover = 0;
        if (slot->primary != 0) {
            if (TCPConn_Poll(slot->primary, 1) == 1) slot->flags.byte.sendUp = 1;
            else slot->flags.byte.sendUp = 0;
            if (slot->primary->state == 0) recover = 1;
        }
        if (slot->secondary != 0) {
            if (TCPConn_Poll(slot->secondary, 1) == 1) slot->flags.byte.recvUp = 1;
            else slot->flags.byte.recvUp = 0;
            if (slot->secondary->state == 0) recover = 1;
            slot->timeout = 0;
        } else {
            if (slot->primary != 0 && slot->primary->state == 6) {
                if (++slot->timeout > 180) recover = 1;
            } else slot->timeout = 0;
        }
        if (recover == 1) {
            if (g_localPcbRole != 0 && slot->hdr.bytes.head.role == g_localPcbRole) {
                PCBCheck_ResetAll(base);
                PCBCheck_StateSet(g_pcbListener);
                g_pcbLinkError = 1;
                g_pcbSyncReady = 0;
                return 1;
            } else {
                PCBCheck_ResetLinks(i);
                if (g_flowTitleActive != 0 && i >= 0 && i < 4) {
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
#pragma pop
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#include "game/types/reg_args.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* PCB link communication unit, .text 0x80083348..0x80086A0C: receive / send /
 * sync-state, sync phases, ring-buffer and slot accessors, boot PCB check,
 * debug overlays and the lifecycle (Process / Shutdown / Init).
 * One TU: the first function (PCBCheck_RecvLinkData) and the last ones
 * (PCBComm_Process / PcbComm_Shutdown / PCBComm_Init) address the .bss pool
 * 0x805A5EC0..0x805AC290 off the same section anchor, every function between
 * them that touches >= 3 pool objects does too, and the weak inline TexMgr
 * destructor used by DrawLinkErrorOverlay sits at the very end of the range
 * (dtor_800869D0: built with -sym on, so the header's inline goes to the
 * header's .text after the file's own, while its extab entry stays where it
 * is generated, right after DrawLinkErrorOverlay). Merged from 24 over-split files; each part keeps its own
 * local views of the pool behind #define/#undef renames
 * (tools/extab_user_renames.json maps X_pN back to X).
 * `&g_pcbHostSnapshots[1]` stays a two-step `addi base,0x6398; addi +0x1c`
 * (mweppc AddPropagation.c refuses to fold a displacement into an add whose
 * alias is a non-local Object).
 * NonMatching: PCBComm_Process (99.95%, see docs/gave_up.md). */
/* .rodata pool 0x80311E38..0x803123B0 (also read by other units). */
/* element type read off the values (all floats), not from code */
extern const float PCBCheckRecv_rodata_80311E38[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};
extern const unsigned int PCBComm_ComputeSyncState_rodata_80312234[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern const char lbl_80312244[15] = "PCB ID : %d OK";
extern const char lbl_80312254[24] = "PCB ID : %d CHECKING...";
extern const char lbl_8031226C[23] = "S PCB %d : %s (port%d)";
extern const char lbl_80312284[35] = "C PCB %d : MY      %d : %02d (%2d)";
extern const char lbl_803122A8[49] = "C PCB %d : %s (P%d:O%d) %s %d:%02d (%02d) E%+04d";
extern const char lbl_803122DC[44] = "C PCB %d : %s (P%d:O%02d) NO recv socket %d";
extern const char lbl_80312308[23] = "ROM READ TIME : %f sec";
extern const char lbl_80312320[23] = "ROM READ MAX  : %f sec";
extern const char lbl_80312338[21] = "\x8C" "W" "\x88" "\xF5" "\x82" "\xF0" "\x8C" "\xC4" "\x82" "\xF1" "\x82" "\xC5" "\x82" "\xAD" "\x82" "\xBE" "\x82" "\xB3" "\x82" "\xA2";
extern const char lbl_80312350[26] = "Please call an attendant.";
extern const char lbl_8031236C[25] = "\x92" "\xCA" "\x90" "M" "\x83" "G" "\x83" "\x89" "\x81" "[" "\x82" "\xAA" "\x94" "\xAD" "\x90" "\xB6" "\x82" "\xB5" "\x82" "\xDC" "\x82" "\xB5" "\x82" "\xBD";
extern const char lbl_80312388[24] = "   Link error occurred.";
extern const char lbl_803123A0[14] = "PROCESS_ERROR";
/* Preserve the declaration order of the shared communication buffers. */
C_REGION_END
#pragma cplusplus on
unsigned char g_pcbBlockMessage[0x204];
BroadcastSlot PCBComm_BuildBroadcastSlot_bss_805A60C4;
unsigned char g_pcbSyncTable[0x1C];
TCPConn *g_pcbOutgoingConns[4];
TCPConn *g_pcbIncomingConns[4];
PcbLinkSlot g_pcbLinkSlots[4];
unsigned char g_pcbCardSnapshots[4][0x45];
unsigned char g_ringBufferBase[64][0xDC];
unsigned char g_pcbHostSnapshots[2][0x1C];
#pragma cplusplus reset
C_REGION_BEGIN
extern unsigned char g_pcbCommEnabled, g_isCommHost;
extern int g_ringReadIdx, g_ringWriteIdx;
extern void* memcpy(void*, const void*, unsigned long);
extern int TCPConn_PollRecvComplete(void*);
extern unsigned short TCPConn_PeekRxMessage(void*, unsigned short*, unsigned char**);
extern unsigned char TCPConn_ConsumeRxMessage(void*);
extern int TCPConn_PollRecv(void*);
extern unsigned char* GetDisplayContext(int);

static inline void PCBCheck_NextPeer(PcbLinkSlot** slot,
                                     unsigned char** output,
                                     unsigned char** status)
{
    ++*slot;
    *output += 0x28;
    *status += 0x45;
}

static inline int PCBCheck_NewestSample(int distance, int start)
{
    distance += start;
    return (distance - 1) % 64;
}

int PCBCheck_RecvLinkData(unsigned char advanceRead)
{
    PcbLinkSlot* slot;
    unsigned char* output;
    unsigned char* status;
    unsigned char* localSample;
    int i;
    unsigned char* payload;
    unsigned short type;
    if (g_pcbCommEnabled == 0) {
        return 0;
    }
    slot = g_pcbLinkSlots;
    output = g_ringBufferBase[0];
    status = g_pcbCardSnapshots[0];
    localSample = (unsigned char *)&PCBComm_BuildBroadcastSlot_bss_805A60C4 + 0x2C;
    for (i = 0; i < 4; ++i, PCBCheck_NextPeer(&slot, &output, &status)) {
        if (slot->flags.byte.local == 1) {
            memcpy(slot, &PCBComm_BuildBroadcastSlot_bss_805A60C4, 0x2C);
            memcpy(slot->samples[slot->writeIndex], localSample, 0x28);
            slot->readIndex = (slot->readIndex + 1) % 64;
            slot->writeIndex = (slot->writeIndex + 1) % 64;
            if (g_isCommHost == 1) {
                memcpy(output, slot->samples[slot->readIndex], 0x28);
            }
        }
        if (slot->secondary != 0) {
            if ((slot->flags.byte.recvUp = 1) != 0) {
                if (TCPConn_PollRecvComplete(slot->secondary) > 0 && i >= 0 && i < 4 && slot->secondary != 0) {
                    slot->flags.byte.received = 1;
                    do {
                        if (TCPConn_PeekRxMessage(slot->secondary, &type, &payload) != 0) {
                            if (type == 1) {
                                unsigned char* packet = payload;
                                memcpy(slot, packet, 0x2C);
                                memcpy(slot->samples[slot->writeIndex], packet + 0x2C, 0x28);
                                slot->writeIndex = (slot->writeIndex + 1) % 64;
                            }
                            if (type == 2) {
                                memcpy(g_ringBufferBase[g_ringWriteIdx], payload, 0xDC);
                                g_ringWriteIdx = (g_ringWriteIdx + 1) % 64;
                            }
                            if (type == 3) {
                                unsigned char* packet = payload;
                                unsigned char* context = GetDisplayContext(i);
                                memcpy(context + *(int*)packet * 0x200, packet + 4, 0x200);
                            }
                            if (type == 4) {
                                memcpy(g_pcbHostSnapshots, payload, 0x1C);
                            }
                            if (type == 5) {
                                memcpy(g_pcbSyncTable, payload, 0x1C);
                            }
                            if (type == 6) {
                                memcpy(status, payload, 0x45);
                            }
                        }
                    } while (TCPConn_ConsumeRxMessage(slot->secondary) == 1);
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
                    memcpy(output, slot->samples[slot->readIndex], 0x28);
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

extern unsigned char g_pcbSyncReady;
extern int g_currentSceneState;
extern int g_localPcbRole;
extern int g_myPcbId;
extern unsigned char *g_localDisplayContext;
extern void PCBComm_BuildBroadcastSlot(void);
extern int PcbConn_TryReceiveAck(void *connection);
extern int TCPConn_EnqueueMessage(void *connection, unsigned short type,
                                 unsigned short length, const void *data);
extern int TCPConn_PollSend(void *connection);

static inline unsigned char *Payload(unsigned char *packet, unsigned long headerSize)
{
    return packet + headerSize;
}

int PCBComm_SendToAllPeers(void)
{
    PcbLinkSlot *peer;
    unsigned char *snapshot;
    unsigned char *block;
    int scene;
    int i;
    if (g_pcbCommEnabled == 0) return 0;
    PCBComm_BuildBroadcastSlot();
    snapshot = Payload(g_pcbHostSnapshots[0], sizeof(g_pcbHostSnapshots[0]));
    block = Payload(g_pcbBlockMessage, sizeof(int));
    scene = g_currentSceneState;
    peer = g_pcbLinkSlots;
    for (i = 0; i < 4; i++, peer++) {
        void *connection = peer->primary;
        if (connection == 0) continue;
        if (scene != 6 && scene != 7 && scene != 8 &&
            scene != 48 && scene != 49 && scene != 50) {
            if (g_localPcbRole <= 1 || peer->hdr.bytes.head.role != g_localPcbRole) {
                if (peer->flags.byte.received == 0) continue;
            } else {
                if (scene < 42 || scene > 44) {
                    if (peer->flags.byte.received == 0) continue;
                }
            }
        }
        if (peer->flags.byte.sendUp != 1) continue;
        PcbConn_TryReceiveAck(connection);
        peer->flags.byte.received = 0;
        if (g_pcbSyncReady == 1)
            TCPConn_EnqueueMessage(peer->primary, 5, 0x1C, g_pcbSyncTable);
        if (g_isCommHost == 1 && peer->hdr.bytes.head.role == g_localPcbRole) {
            TCPConn_EnqueueMessage(peer->primary, 1, 0x54, &PCBComm_BuildBroadcastSlot_bss_805A60C4);
            TCPConn_EnqueueMessage(peer->primary, 2, 0xDC, g_ringBufferBase[0]);
            TCPConn_EnqueueMessage(peer->primary, 4, 0x1C, snapshot);
        } else {
            TCPConn_EnqueueMessage(peer->primary, 1, 0x54, &PCBComm_BuildBroadcastSlot_bss_805A60C4);
        }
        if (peer->flags.byte.blocks != 0) {
            int index = peer->flags.byte.blocks - 1;
            *(int *)g_pcbBlockMessage = index;
            memcpy(block, g_localDisplayContext + index * 0x200, 0x200);
            TCPConn_EnqueueMessage(peer->primary, 3, 0x204, g_pcbBlockMessage);
            peer->flags.byte.blocks = peer->flags.byte.blocks - 1;
        }
        if (peer->flags.byte.cardPending != 0) {
            TCPConn_EnqueueMessage(peer->primary, 6, 0x45,
                                   (unsigned char *)g_pcbCardSnapshots +
                                   (g_myPcbId - 1) * 0x45);
            peer->flags.byte.cardPending = 0;
        }
        TCPConn_PollSend(peer->primary);
    }
    return 1;
}

/* Only the communication bytes observed in ComputeSyncState are described. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CardRow { u8 bytes[0x45]; } CardRow;
typedef struct CardPointers { CardRow* row[4]; } CardPointers;
typedef struct CommStorage {
    u8 pad0[0x258];
    u8 sync[8];
    u8 pad260[0x34];
    PcbLinkSlot peer[4];
    CardRow card[4];
    u8 pad2C98[0x3700];
    PcbSyncSnapshot output[2];
} CommStorage;

#define PCBComm_ComputeSyncState_rodata_80312234 ((const CardPointers *)PCBComm_ComputeSyncState_rodata_80312234)
extern int g_localPcbRole, g_currentSceneState;
extern u8 PCBCheckRecv_data_806CEFC8;
/* Actual callee: no incoming arguments, r3 is a 15-bit integer. */
extern int rand(void);
/* Actual callee reads four pointer words through r3 and returns an integer. */
extern int CardSnapshot_ResolveCommonItems(CardRow** rows);

static inline u8 PeersReady(int role)
{
    int i;
    u8 ready = 1;
    if (role != 0) {
        unsigned int scene = g_currentSceneState;
        PcbLinkSlot* peer = (PcbLinkSlot *)g_pcbLinkSlots;
        for (i = 0; i < 4; ++i, ++peer)
            if (peer->hdr.bytes.head.role == role &&
                PCB_HDR_SCENE(peer->hdr.word) != scene) ready = 0;
    }
    return ready;
}

static inline void PeersReady2(int role, u8 *ready)
{
    int i;
    if (role != 0) {
        unsigned int scene = g_currentSceneState;
        PcbLinkSlot* peer = (PcbLinkSlot *)g_pcbLinkSlots;
        for (i = 0; i < 4; ++i, ++peer)
            if (peer->hdr.bytes.head.role == role &&
                PCB_HDR_SCENE(peer->hdr.word) != scene) *ready = 0;
    }
}

static inline int RoleCount(int role)
{
    int count;
    int i;
    if (role == 0) return 1;
    count = 0;
    for (i = 0; i < 4; ++i)
        if (g_pcbSyncTable[i + 4] == role) ++count;
    return count;
}

static inline void CountModeVotes(PcbLinkSlot* peer, int* votes, int role)
{
    int i;
    for (i = 0; i < 3; ++i) votes[i] = 0;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.classes.bytes.cc];
}

static inline void CountTrackVotes(PcbLinkSlot* peer, int* votes, int role)
{
    int i;
    for (i = 0; i < 16; ++i) votes[i] = 0;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.round.round];
}

static inline void CountOptionVotes(PcbLinkSlot* peer, int* votes, int role)
{
    int i;
    for (i = 0; i < 2; ++i) votes[i] = 0;
    for (i = 0; i < 4; ++i, ++peer)
        if (peer->hdr.bytes.head.role == role)
            ++votes[peer->info.round.reverse];
}

static inline PcbSyncSnapshot* HostOutput(CommStorage* storage)
{
    if (g_isCommHost == 0) return 0;
    if (g_localPcbRole == 0) return 0;
    return &((PcbSyncSnapshot *)g_pcbHostSnapshots)[1];
}

static inline void SelectRoleCards(PcbLinkSlot* peer, CardRow* card,
                                   CardPointers* cards, int role)
{
    int i;
    for (i = 0; i < 4; ++i, ++peer, ++card) {
        if (peer->hdr.bytes.head.role == role) cards->row[i] = card;
        else cards->row[i] = 0;
    }
}

static inline void MarkUsedCharacters(PcbLinkSlot* peer, u8* used, int role)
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
    CardPointers cards;
    u8 usedCharacters[13];
    int optionVotes[2];
    u8 usedPositions[4];
    int positionCount;
    int characterCount;
    CommStorage* storage = (CommStorage*)g_pcbBlockMessage;
    PcbLinkSlot* firstPeer;
    PcbSyncSnapshot* out = HostOutput(storage);
    PcbLinkSlot* peer;
    int i, winner, role;
    u8 ready;

    if (out == 0) {
        if (g_localPcbRole != 0) return 0;
        out = &((PcbSyncSnapshot *)g_pcbHostSnapshots)[0];
    }
    ready = 1;
    PeersReady2(g_localPcbRole, &ready);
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
        CardRow* card = (CardRow *)g_pcbCardSnapshots;
        firstPeer = g_pcbLinkSlots;
        peer = firstPeer;
        cards = PCBComm_ComputeSyncState_rodata_80312234[0];
        role = g_localPcbRole;
        SelectRoleCards(peer, card, &cards, role);
        out->commonItem = CardSnapshot_ResolveCommonItems(cards.row);
        positionCount = 0;
        for (i = 0; i < 4; ++i) usedPositions[i] = 0;
        for (; positionCount < 4 - RoleCount(g_localPcbRole); ++positionCount)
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
        for (i = 0; i < 13; ++i) usedCharacters[i] = 0;
        MarkUsedCharacters(firstPeer, usedCharacters, g_localPcbRole);
        do {
            int character = rand() % 13;
            if (usedCharacters[character] == 0) {
                usedCharacters[character] = 1;
                out->randomCharacter[characterCount++] = character;
            }
        } while (characterCount < 2);
    }
    if (PCBCheckRecv_data_806CEFC8 != 0) ++out->sequence;
    else PCBCheckRecv_data_806CEFC8 = 1;
    return 1;
}
#undef PCBComm_ComputeSyncState_rodata_80312234

/* ==== PCBCommPhase5.c ==== */
extern char g_pcbSyncPhasePerPcb[4];

extern float PCBCheckRecv_bss_806D11C0[2];
/* Two adjacent timestamp words: high at 11C8, low at 11CC. */
extern long long PCBCheckRecv_bss_806D11C8;
extern long long OSGetTime(void);
extern long long __div2i(long long numerator, long long denominator);
extern const float lbl_806D3158, lbl_806D315C, lbl_806D3160;
extern const float lbl_806D3164, lbl_806D3168;

int PCBComm_UpdateSyncPhase5(void)
{
    char *phases;
    int roleCount = 0;
    int sceneCount = 0;
    int first = -1;
    unsigned char truncate = 0;
    unsigned char reset = 0;
    PcbLinkSlot *slots;
    PcbLinkSlot *slot;
    char *phase;
    int i;
    float elapsed = (float)__div2i(OSGetTime() - PCBCheckRecv_bss_806D11C8,
        (long long)((*(volatile unsigned int *)0x800000F8 >> 2) / 1000));
    elapsed /= lbl_806D3158;
    if (elapsed <= lbl_806D315C) {
        PCBCheckRecv_bss_806D11C0[1] = lbl_806D3160;
        return 1;
    }
    slot = slots = g_pcbLinkSlots;
    phase = phases = g_pcbSyncPhasePerPcb;
    for (i = 0; i < 4;) {
        unsigned int role;
        if (PCB_HDR_SCENE(slot->hdr.word) == 50) ++sceneCount;
        role = slot->hdr.bytes.head.role;
        if (role == 5) {
            if (first == -1) first = i;
            *phase = 5;
            ++roleCount;
            if (slot->hdr.bytes.state.entryPressed == 1) {
                slot->hdr.bytes.state.entryPressed = 0;
                truncate = 1;
            }
            if (slot->hdr.bytes.state.creditChanged == 1) {
                slot->hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
        } else {
            if (slot->hdr.bytes.state.creditChanged == 1 && role == 5) {
                slot->hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
            if (PCB_HDR_SCENE(slot->hdr.word) == 48) *phase = 5;
        }
        ++slot;
        ++phase;
        ++i;
    }
    if (sceneCount > 0 && roleCount == sceneCount) {
        unsigned char *out = g_pcbSyncTable;
        for (i = 0; i < 4; ++i, ++slots, ++out) {
            if (roleCount >= 2) {
                if (slots->hdr.bytes.head.role == 5) out[4] = first + 2;
            } else {
                if (slots->hdr.bytes.head.role == 5) out[4] = 0;
            }
        }
        PCBCheckRecv_bss_806D11C8 = OSGetTime();
    }
    {
        unsigned char idle = 1;
        if (roleCount > 0) {
            float timer;
            PCBCheckRecv_bss_806D11C0[1] -= lbl_806D3164;
            if (truncate) PCBCheckRecv_bss_806D11C0[1] = (int)PCBCheckRecv_bss_806D11C0[1];
            if (reset) PCBCheckRecv_bss_806D11C0[1] = lbl_806D3168;
            timer = PCBCheckRecv_bss_806D11C0[1];
            {
                char *cursor = phases;
                unsigned char *out = g_pcbSyncTable;
                for (i = 0; i < 4; ++i, ++cursor, out += 4) {
                    if (*cursor == 5) {
                        *(float *)(out + 8) = timer;
                        idle = 0;
                    }
                }
            }
        }
        if (idle) PCBCheckRecv_bss_806D11C0[1] = lbl_806D3168;
    }
    return 1;
}

/* ==== PCBCommPhase1.c ==== */

extern char g_pcbSyncPhasePerPcb[4];

extern float PCBCheckRecv_bss_806D11C0[2];
extern const float lbl_806D3164;
extern const float lbl_806D316C;

int PCBComm_UpdateSyncPhase1(void)
{
    PcbLinkSlot *slots;
    PcbLinkSlot *slot;
    char *phase;
    char *phases;
    int roleCount = 0;
    int sceneCount = 0;
    int first = -1;
    unsigned char truncate = 0;
    unsigned char reset = 0;
    int i;
    slot = slots = g_pcbLinkSlots;
    phase = phases = g_pcbSyncPhasePerPcb;
    for (i = 0; i < 4;) {
        unsigned int role;
        if (PCB_HDR_SCENE(slot->hdr.word) == 8) ++sceneCount;
        role = slot->hdr.bytes.head.role;
        if (role == 1) {
            if (first == -1) first = i;
            *phase = 1;
            ++roleCount;
            if (slot->hdr.bytes.state.entryPressed == 1) {
                slot->hdr.bytes.state.entryPressed = 0;
                truncate = 1;
            }
            if (slot->hdr.bytes.state.creditChanged == 1) {
                slot->hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
        } else {
            if (slot->hdr.bytes.state.creditChanged == 1 && role == 0) {
                slot->hdr.bytes.state.creditChanged = 0;
                reset = 1;
            }
            if (PCB_HDR_SCENE(slot->hdr.word) == 6) *phase = 1;
        }
        ++slot;
        ++phase;
        ++i;
    }
    if (sceneCount > 0 && roleCount == sceneCount) {
        unsigned char *out = g_pcbSyncTable;
        for (i = 0; i < 4; ++i, ++slots, ++out) {
            if (roleCount >= 2) {
                if (slots->hdr.bytes.head.role == 1) out[4] = first + 2;
            } else {
                if (slots->hdr.bytes.head.role == 1) out[4] = 0;
            }
        }
    }
    {
        unsigned char idle = 1;
        if (roleCount > 0) {
            float timer;
            PCBCheckRecv_bss_806D11C0[0] -= lbl_806D3164;
            if (truncate) PCBCheckRecv_bss_806D11C0[0] = (int)PCBCheckRecv_bss_806D11C0[0];
            if (reset) PCBCheckRecv_bss_806D11C0[0] = lbl_806D316C;
            timer = PCBCheckRecv_bss_806D11C0[0];
            {
                unsigned char *out = g_pcbSyncTable;
                phase = phases;
                for (i = 0; i < 4; ++i, ++phase, out += 4) {
                    if (*phase == 1) {
                        *(float *)(out + 8) = timer;
                        idle = 0;
                    }
                }
            }
        }
        if (idle) PCBCheckRecv_bss_806D11C0[0] = lbl_806D316C;
    }
    return 1;
}
#undef g_pcbLinkSlots

/* ==== CommBroadcast.c ==== */
#define CommEntry CommEntry_p3
#define g_ringBufferBase ((CommEntry *)g_ringBufferBase)
/* Per-kart lap and rank bytes in the current ring-buffer entry (see
 * RingBuffer_Getters.c for the entry layout). The host reads its local
 * entry 0; clients read the entry at g_ringReadIdx. */

typedef struct CommRankNibbles {
    BITFIELDS2(signed char kart0:4, signed char kart1:4)
    BITFIELDS2(signed char kart2:4, signed char kart3:4)
} CommRankNibbles;

typedef struct CommEntry {
    unsigned char pad00[0xd4];
    CommRankNibbles rank; /* 0xD4 */
    unsigned char lap[4]; /* 0xD6 */
    unsigned char padDA[2];
} CommEntry;

extern unsigned char g_isCommHost;
extern int g_ringReadIdx;
extern int g_ringWriteIdx;

static inline CommEntry *CommBroadcast_CurrentEntry(void)
{
    if (g_isCommHost == 1) {
        return g_ringBufferBase;
    }
    return &g_ringBufferBase[g_ringReadIdx];
}

unsigned char CommBroadcast_GetKartLap(int kart)
{
    return CommBroadcast_CurrentEntry()->lap[kart];
}

void CommBroadcast_SetKartLap(int kart, unsigned char lap)
{
    CommBroadcast_CurrentEntry()->lap[kart] = lap;
}

int CommBroadcast_GetKartRankNibble(int kart)
{
    CommEntry *entry = CommBroadcast_CurrentEntry();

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

void CommBroadcast_SetKartRankNibble(int kart, int rank)
{
    CommEntry *entry = CommBroadcast_CurrentEntry();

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

unsigned char CommBroadcast_ScanForMySyncMatch(void)
{
    unsigned char i = 0;

    while (g_ringWriteIdx != (g_ringReadIdx + i) % 64) {
        i++;
    }
    return i;
}
#undef CommEntry
#undef g_ringBufferBase

/* ==== BootPCBCheck.cpp ==== */
C_REGION_END
#pragma cplusplus on
/* Boot-time PCB link check screen, 0x80084A84..0x80084D98. */

struct BootInput {
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual bool IsPressed(int mask);
};

extern "C" {

extern void *g_bootPcbCheckDisplay;
extern int PCBCheckRecv_bss_806D11BC;
extern const float lbl_806D315C;

extern const char lbl_806D3170[5];
extern const char lbl_806D3178[5];
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
void DisplayContext_Flush(void *ctx);
}

extern "C" int BootPCBCheck_Display(void)
{
    int i;

    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            DrawText(g_bootPcbCheckDisplay, 0x54, (i + 1) * 0x18, 7, lbl_806D315C, lbl_80312244, i + 1);
        } else if (g_pcbLinkSlots[i].primary != 0 && g_pcbLinkSlots[i].secondary != 0) {
            DrawText(g_bootPcbCheckDisplay, 0x54, (i + 1) * 0x18, 7, lbl_806D315C, lbl_80312244, i + 1);
        } else {
            DrawText(g_bootPcbCheckDisplay, 0x54, (i + 1) * 0x18, 7, lbl_806D315C, lbl_80312254, i + 1);
        }
    }
    DrawText(g_bootPcbCheckDisplay, 0xE, 0x18, 7, lbl_806D315C, lbl_806D3170);
    DrawText(g_bootPcbCheckDisplay, 0x24C, 0x18, 7, lbl_806D315C, lbl_806D3178, PCBCheckRecv_bss_806D11BC / 60);
    DisplayContext_Flush(g_bootPcbCheckDisplay);
    return 1;
}

extern "C" int BootPCBCheck_Poll(void)
{
    BootInput *input = (BootInput *)InputMgr_GetPlayer(GetInputManager(), 0);
    int n = 0;
    int i;

    if (g_bootPcbCheckDisplay == 0) {
        return 0;
    }
    if (PCBCheckRecv_bss_806D11BC <= 0) {
        return 0;
    }
    PCBCheckRecv_bss_806D11BC--;
    for (i = 0; i < 4; i++) {
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            n++;
        } else if (g_pcbLinkSlots[i].flags.byte.sendUp == 1 && g_pcbLinkSlots[i].flags.byte.recvUp == 1) {
            n++;
        }
    }
    if (n == 4) {
        PCBCheckRecv_bss_806D11BC = 0;
    }
    if (input->IsPressed(0x2000) && input->IsPressed(0x400)) {
        PCBCheckRecv_bss_806D11BC = 0;
    }
    return 1;
}
#pragma cplusplus off
C_REGION_BEGIN

/* ==== BootNotice_CheckEnterCondition.c ==== */
#define g_bootPcbCheckDisplay lbl_806D11B8_p5
/*
 * BootNotice_CheckEnterCondition @ 0x80084D98 (size 0x60).
 *
 * Gate check called from BootDispatcher (0x8002F0C0) before entering the
 * 599-frame "notice" loop (4-cabinet PCB linkup notice). Returns 1 to
 * authorize entry, 0 to skip.
 *
 * Behaviour:
 *   - if (g_BootNoticeArm == 0) return 0;            (g_bootPcbCheckDisplay)
 *   - if (g_BootNoticeOverlay == 0)                  (g_displayContext)
 *         DisplayContext_Dtor(g_BootNoticeOverlay, 1);       (cleanup, value is 0)
 *         g_BootNoticeOverlay = 0;                   (dead store: emitted)
 *   - g_BootNoticeArm = 0;
 *   - SetSyncTarget(2);
 *   - return 1;
 *
 * extab/extabindex entries are present in the target (Large Frame, no GPR
 * save, header word 0x00080000). Emitted via #pragma exceptions on/reset so
 * CW auto-generates them.
 */

extern unsigned int g_bootPcbCheckDisplay;   // .sbss size 0x4: notice-arm flag
extern unsigned int g_displayContext;   // .sbss size 0x8: notice overlay alloc slot
extern void DisplayContext_Dtor(unsigned int p, int q);
extern void SetSyncTarget(int target);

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
#undef g_bootPcbCheckDisplay

/* ==== BootPCBCheck_Init.c ==== */
#define g_pcbListener g_pcbListener_p6
#define g_bootPcbCheckDisplay lbl_806D11B8_p6
#define PCBCheckRecv_bss_806D11BC lbl_806D11BC_p6
/*
 * BootPCBCheck_Init @ 0x80084DF8 (size 0x90).
 *
 * Idempotent initializer for the 4-cabinet PCB-link "boot PCB check" task.
 * Lazily allocates a 0xD8-byte state buffer, runs DisplayContext_Init on it,
 * publishes the pointer to two .sbss slots, registers the polling callback
 * (PCBCheck_StateSet) against g_pcbListener, raises the sync target to 0x36
 * and arms the 0xE10 (3600-frame / 60 s) wait counter.
 *
 *   - if (g_BootPCBCheckArm != 0) return 0;            (g_bootPcbCheckDisplay -- gate)
 *   - if (g_BootPCBCheckBuf == 0) {                    (g_displayContext)
 *         buf = Alloc(0xD8);
 *         if (buf != 0) DisplayContext_Init();
 *         g_BootPCBCheckBuf = buf;
 *     }
 *   - g_BootPCBCheckArm = g_BootPCBCheckBuf;
 *   - if (g_BootPCBCheckBuf == 0) return 0;
 *   - SetSyncTarget(0x36);
 *   - PCBCheck_StateSet(g_pcbListener);
 *   - g_BootPCBCheckTimer = 0xE10;
 *   - return 1;
 *
 * The target carries a 24-byte extab with a DELETEPOINTER cleanup for r31
 * (the freshly Alloc'd buffer) calling MemoryManager_TimedFree (=
 * MemoryManager_TimedFree). The cleanup range covers PC=0..0x44 -- through the
 * `bl PCBCheck_StateSet` call, so if any of Alloc / DisplayContext_Init /
 * SetSyncTarget / PCBCheck_StateSet throws, the just-allocated buffer is
 * freed before re-raising: a C++ new-expression of a class whose
 * constructor is DisplayContext_Init.
 */

extern void *Alloc(int size);
extern void DisplayContext_Init(REG_ARGS1(void *self));
extern void SetSyncTarget(int target);
extern void MemoryManager_TimedFree(void *);

extern unsigned int g_bootPcbCheckDisplay;   // .sbss size 0x4: gate (init done flag, holds buf ptr)
extern unsigned int PCBCheckRecv_bss_806D11BC;   // .sbss size 0x4: 60s wait counter
extern unsigned int g_displayContext;   // .sbss size 0x8: allocated state buffer ptr
extern unsigned int g_pcbListener;  // .sbss size 0x4: PCB listener handle

/* --- forward decl --- */
int BootPCBCheck_Init(void);

C_REGION_END
#pragma cplusplus on
/* The 0xD8-byte boot-check display context; new-expression cleanup frees
 * it (operator delete = MemoryManager_TimedFree) if the constructor throws. */
#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p);
#include "game/types/DisplayContext.h"

extern "C" int BootPCBCheck_Init(void) {
    if (g_bootPcbCheckDisplay != 0) {
        return 0;
    }
    if (g_displayContext == 0) {
        g_displayContext = (unsigned int)new DisplayContext;
    }
    g_bootPcbCheckDisplay = g_displayContext;
    if (g_displayContext == 0) {
        return 0;
    }
    SetSyncTarget(0x36);
    PCBCheck_StateSet((void *)g_pcbListener);
    PCBCheckRecv_bss_806D11BC = 0xE10;
    return 1;
}
#pragma cplusplus off
C_REGION_BEGIN
#undef g_pcbListener
#undef g_bootPcbCheckDisplay
#undef PCBCheckRecv_bss_806D11BC

/* ==== SetPcbScratchFlag_806d11a4.c ==== */
extern unsigned int g_pcbEntryPressed;

void PCBComm_SetEntryPressed(void) {
    g_pcbEntryPressed = 1;
}

/* ==== PCBCommSnapshot.c ==== */

extern int g_localPcbRole, g_myPcbId;
extern unsigned char g_isCommHost;
extern PlayerData g_playerData;

/* The caller supplies an extra mode argument; the observed callee ignores it. */
extern void* card_pack(void* source, void* destination, int mode);

int PCBComm_PackAndTriggerCardSnapshot(void)
{
    if (g_localPcbRole == 0) return 0;
    card_pack(&g_playerData, g_pcbCardSnapshots[g_myPcbId - 1], 1);
    if (g_isCommHost == 0) {
        PcbLinkSlot* slot = g_pcbLinkSlots;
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

/* ==== ResetIOPorts.c ==== */
#define GetDisplayContext GetDisplayContext_p9
#define g_localDisplayContext lbl_806D11B0_p9
/* ResetIOPorts @ 0x80084FF0, 192 bytes. */

extern int g_localPcbRole;
extern int g_myPcbId;
extern void *g_localDisplayContext;
extern void *GetDisplayContext(int pcbIndex);

int ResetIOPorts(void) {
    int role;
    PcbLinkSlot *port;
    int i;

    if (g_localPcbRole == 0) {
        return 0;
    }
    g_localDisplayContext = GetDisplayContext(g_myPcbId - 1);
    role = g_localPcbRole;
    port = g_pcbLinkSlots;
    for (i = 0; i < 4; i++, port++) {
        if (port->hdr.bytes.head.role == role) {
            port->flags.byte.blocks = 0x40; /* resend the whole display context */
        }
    }
    return 1;
}
#undef GetDisplayContext
#undef g_localDisplayContext

/* ==== PcbSyncTable_Ptr.c ==== */
void *PcbSyncTable_Ptr(void)
{
    return g_pcbSyncTable;
}

/* ==== SyncSlot.c ==== */
#define g_pcbHostSnapshots ((unsigned char *)g_pcbHostSnapshots)
/*
 * msg_type 4 sync slot helpers.
 *
 * Two 0x1C-byte slots sit back-to-back at g_pcbHostSnapshots (recv) and
 * g_pcbHostSnapshots + 0x1C (host send).
 */

extern unsigned char g_isCommHost;
extern int g_localPcbRole;

extern void *memset(void *, int, unsigned long);

void *SyncSlot_GetHostSend(void) {
    unsigned char *p;
    if (g_isCommHost == 0) return (void *)0;
    p = &g_pcbHostSnapshots[0x1c];
    if (g_localPcbRole != 0) return p;
    return (void *)0;
}

void *SyncSlot_GetRecv(void) {
    return g_pcbHostSnapshots;
}

void SyncSlot_Reset(void) {
    int i;

    for (i = 0; i < 2; i++) {
        memset(g_pcbHostSnapshots + i * 0x1c, 0, 0x1c);
    }
}
#undef g_pcbHostSnapshots

/* ==== CommBroadcast_ClearTable.c ==== */
#define g_ringBufferBase ((CommEntry *)g_ringBufferBase)
/* Clear all 64 ring-buffer entries and rewind the indices. */
typedef struct CommEntry {
    unsigned char data[0xdc];
} CommEntry;

extern int g_ringReadIdx;
extern int g_ringWriteIdx;
extern void *memset(void *dst, int c, unsigned long n);

void CommBroadcast_ClearTable(void)
{
    int i;

    g_ringWriteIdx = 1;
    g_ringReadIdx = 0;
    for (i = 0; i < 0x40; i++) {
        memset(&g_ringBufferBase[i], 0, sizeof(CommEntry));
    }
}
#undef g_ringBufferBase

/* ==== PcbSlotReset.c ==== */

extern void *memset(void *dest, int value, unsigned long size);

static inline void ResetScratchSlot(PcbLinkSlot *slot, int index)
{
    unsigned char *cursor;
    int row;
    if (index < 0 || index >= 4) return;
    if (slot->flags.byte.local == 1) {
        slot->readIndex = 0;
        slot->writeIndex = 2;
    } else {
        slot->readIndex = 0;
        slot->writeIndex = 1;
    }
    for (row = 0, cursor = (unsigned char *)slot; row < 64; ++row, cursor += 0x28) {
        memset(cursor + 0x2C, 0, 0x28);
    }
}

void PcbSlot_ResetScratchAreas(void)
{
    int index;
    for (index = 0; index < 4; ++index) {
        ResetScratchSlot(&g_pcbLinkSlots[index], index);
    }
}

/* ==== RingBuffer_Getters.c ==== */
#define g_ringBufferBase ((unsigned char *)g_ringBufferBase)
/*
 * Ring buffer slot accessors (PCB inter-host communication).
 *
 * Layout per ring entry (0xdc bytes):
 *   +0x00 .. +0x9F : 4 KartSlot entries (0x28 bytes each)
 *   +0xA0 .. +0xFF : 4 RankSlot entries (0x18 bytes each)
 *
 * Host writes into the local ring (read_idx == 0 view).
 * Clients index into a 16-entry ring at g_ringBufferBase + g_ringReadIdx * 0xdc.
 */

extern unsigned char g_isCommHost;
extern int g_ringReadIdx;

void *RingBuffer_GetRankSlot(int kartIdx) {
    if (kartIdx < 0 || kartIdx >= 4) {
        return (void *)0;
    }
    if (g_isCommHost == 1) {
        return g_ringBufferBase + kartIdx * 0x18 + 0xa0;
    }
    return g_ringBufferBase + g_ringReadIdx * 0xdc + kartIdx * 0x18 + 0xa0;
}

void *RingBuffer_GetEntryHead(void) {
    if (g_isCommHost == 1) {
        return &g_ringBufferBase[0];
    }
    return &g_ringBufferBase[g_ringReadIdx * 0xdc];
}

void *RingBuffer_GetKartSlot(int kartIdx) {
    if (kartIdx < 0 || kartIdx >= 4) {
        return (void *)0;
    }
    if (g_isCommHost == 1) {
        return &g_ringBufferBase[kartIdx * 0x28];
    }
    return &g_ringBufferBase[g_ringReadIdx * 0xdc] + kartIdx * 0x28;
}
#undef g_ringBufferBase

/* ==== PcbSlotSync.c ==== */
#define lbl_806D3160 lbl_806D3160_p15

extern int g_myPcbId;
extern float lbl_806D3160;

PcbLinkSlot *PcbSlot_GetByIndex(int index)
{
    if (index < 0 || index >= 4) return 0;
    return &g_pcbLinkSlots[index];
}

unsigned int PcbSlot_GetSceneByIndex(int index)
{
    if (index < 0 || index >= 4) return 0;
    return PCB_HDR_SCENE(g_pcbLinkSlots[index].hdr.word);
}

static inline unsigned int FinalReadyFlag(const PcbLinkFlags *ready)
{
    return ready->byte.recvUp;
}

static inline int ReadyByte(const PcbLinkFlags *ready)
{
    if (ready->byte.local == 1) return 0;
    if (ready->byte.sendUp == 0) return 0;
    return (unsigned int)(-(int)FinalReadyFlag(ready) | (int)FinalReadyFlag(ready)) >> 31;
}

int PcbSlot_IsReadyByIndex(int index)
{
    if (index < 0 || index >= 4) return 0;
    return ReadyByte(&g_pcbLinkSlots[index].flags);
}

float PcbSyncTable_LookupValueByState(int state)
{
    int i;
    for (i = 0; i < 4; ++i) {
        if (g_pcbSyncTable[4 + i] == state)
            return ((float *)(g_pcbSyncTable + 8))[i];
    }
    return lbl_806D3160;
}

float PcbSyncTable_GetMyValue(void)
{
    return ((float *)(g_pcbSyncTable + 4))[g_myPcbId];
}

int PcbSyncTable_MyFlagIsSet(void)
{
    return g_pcbSyncTable[3 + g_myPcbId] != 0;
}
#undef lbl_806D3160

/* ==== PCBCommHostConfirm.c ==== */
/* Only the observed sync bytes are viewed here; globals retain their ownership. */

extern int g_currentSceneState;
extern int g_myPcbId;
extern unsigned char g_pcbSyncReady;
extern unsigned char g_isCommHost;
extern void SetLocalPcbRole(int role);

int PCBComm_ConfirmHostBattle(void)
{
    int scene = g_currentSceneState;
    unsigned char *slot = g_pcbSyncTable + g_myPcbId;
    unsigned char role = slot[3];
    if (scene != 50) return 0;
    if (role == 5) return 0;
    if (g_pcbSyncReady == 0 && slot[-1] != 50) return 0;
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

int PCBComm_ConfirmHostLobby(void)
{
    int scene = g_currentSceneState;
    unsigned char *slot = g_pcbSyncTable + g_myPcbId;
    unsigned char role = slot[3];
    if (scene != 8) return 0;
    if (role == 1) return 0;
    if (g_pcbSyncReady == 0 && slot[-1] != 8) return 0;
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

/* ==== PcbSync_AnyPeer.c ==== */
/* PCB sync-table peer scan, 0x80085648..0x800856CC. */

extern int g_myPcbId;

int PcbSync_AnyPeerAtState5(void)
{
    int i;
    int st;

    for (i = 0; i < 4; i++) {
        if (i != g_myPcbId - 1) {
            st = g_pcbSyncTable[4 + i];
            if (st == 5) {
                return st;
            }
        }
    }
    return 0;
}

/* ==== PCBComm_PromoteToClientConfirmed.c ==== */
extern void SetLocalPcbRole(int);

int PCBComm_PromoteToClientConfirmed(void) {
    SetLocalPcbRole(5);
    return 1;
}

/* ==== PcbSync_Counts.c ==== */
#define g_pcbHostSnapshots ((signed char *)g_pcbHostSnapshots)
/* PCB sync-table and link-slot peer counters, 0x800856F4..0x80085DD8. */

extern int g_myPcbId;
extern int g_localPcbRole;
extern int g_currentSceneState;

#define PCB_SLOT_SCENE(s) PCB_HDR_SCENE((s)->hdr.word)

#define PCB_IS_JOINED(s, i, self) ((i) == (self) || ((s)->flags.byte.sendUp && (s)->flags.byte.recvUp))

int PcbSync_CountPeersAtSyncTargetPair_0_or_1(void)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable[4 + i] == 5) {
            if (g_pcbSyncTable[i] == '1') {
                n++;
            }
            if (g_pcbSyncTable[i] == '0') {
                n++;
            }
        }
    }
    return n;
}

int PcbSync_CountPeersAtSyncTargetPair_1_or_2(void)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable[4 + i] == 5) {
            if (g_pcbSyncTable[i] == '1') {
                n++;
            }
            if (g_pcbSyncTable[i] == '2') {
                n++;
            }
        }
    }
    return n;
}

int CountPeersInBattleWithRole(int role)
{
    int n = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if (g_pcbSyncTable[i] == '2' && g_pcbSyncTable[4 + i] == role) {
            n++;
        }
    }
    return n;
}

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
        if (g_pcbSyncTable[4 + i] == role) {
            n++;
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

static inline int PcbSync_CountJoined(void)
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
    int n = PcbSync_CountJoined();
    int i;

    for (i = 0; i < 4; i++) {
        if (PCB_IS_JOINED(&g_pcbLinkSlots[i], i, g_myPcbId - 1) && PCB_SLOT_SCENE(&g_pcbLinkSlots[i]) >= 8) {
            n--;
        }
    }
    return n;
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

int IsSyncReached(void)
{
    return g_pcbHostSnapshots[8] == g_currentSceneState;
}

int PcbSync_AlwaysZero_Stub(void)
{
    return 0;
}
#undef PCB_SLOT_SCENE
#undef PCB_IS_JOINED
#undef g_pcbHostSnapshots

/* ==== SyncSlot_ApplyCourseChoice.c ==== */
#define g_pcbHostSnapshots ((unsigned short *)g_pcbHostSnapshots)
/*
 * SyncSlot_ApplyCourseChoice
 *   Reads the sync-slot byte at g_pcbHostSnapshots (delivered via msg_type 4) and
 *   applies the selected cup/course/lap-flag to the local race configuration.
 *
 *   Bit layout of g_pcbHostSnapshots (halfword):
 *     bits[10:4] = cupId  (7-bit, fed to GetCourseSelectEntry)
 *     bit[3]     = "lap shifted" flag (passed as 4th arg to SetCourseParams)
 *
 *   The selected cupId is also cached at g_syncCupId for later reads.
 *
 *   Held in its own TU (separate from SyncSlot.c) because SyncSlot.c declares
 *   g_pcbHostSnapshots as an `unsigned char[0x38]` blob to satisfy the manual asm
 *   prologue in SyncSlot_Reset; this function needs the same address treated
 *   as halfword-aligned storage to reproduce the target's lhz/lbz access mix.
 */

extern unsigned int g_syncCupId;

extern int *GetCourseSelectEntry(int cupId);
extern void SetCourseParams(int arg0, int arg1, int arg2, int lapShifted);

int SyncSlot_ApplyCourseChoice(void) {
    int *entry = GetCourseSelectEntry((g_pcbHostSnapshots[0] >> 4) & 0x7f);
    SetCourseParams(entry[0], entry[1], entry[2],
                    (((unsigned char *)g_pcbHostSnapshots)[1] >> 3) & 1);
    g_syncCupId = (g_pcbHostSnapshots[0] >> 4) & 0x7f;
    return 1;
}
#undef g_pcbHostSnapshots

/* ==== PcbDebugOverlay.c ==== */
#define FKTex FKTex_p21
/*
 * PCB link debug overlay, 0x80085E3C..0x8008604C.
 *
 * Owns the shared .rodata pool at 0x80311E38..0x803123B0, also used by
 * PcbDebugOverlay_link.cpp and other units. Keep the original pool order.
 *
 * Connection accessors preserve the original inline register lifetimes.
 */

typedef struct PcbListenerView {
    unsigned char pad_00[0x18];
    int port;
} PcbListenerView;

typedef struct FKTex {
    unsigned char pad_00[0x18];
    int pad_18;
    int pad_1C;
    int pad_20;
    unsigned char pad_24[0x200];
} FKTex;

extern unsigned char g_pcbCommEnabled;
extern unsigned char g_pcbLinkError;
extern PcbListenerView *g_pcbListener;
extern int g_myPcbId;
extern const float lbl_806D3180;
extern const float lbl_806D3184;
extern const float lbl_806D3188;
extern const float lbl_806D318C;
extern const float lbl_806D3190;
extern const float lbl_806D3194;

extern void OverlayText(int layer, int x, int y, const char *fmt, ...);
extern const char *PcbListener_GetStateName(PcbListenerView *listener);
extern const char *PcbConn_GetStateName(TCPConn *conn);
extern float DVDLoad_GetLastReadSec(void);
extern float DVDLoad_GetMaxReadSec(void);
extern void TexMgr_Init(FKTex *tex);
extern void TexMgr_SetTexture(FKTex *tex, const char *name, ...);
extern void TexMgr_SetPos(FKTex *tex, float x, float y);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *list, FKTex *tex, int flags);
extern int isJapanese(void);
extern void SpriteHandle_DrawSingleLayer(int arg);

#define PCB_SLOT_SCENE(s) PCB_HDR_SCENE((s)->hdr.word)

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
    PcbListenerView *listener;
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
        OverlayText(1, 0, 1, lbl_8031226C, g_myPcbId, PcbListener_GetStateName(listener), listener->port);
    }
    for (i = 0; i < 4; i++) {
        r = g_pcbLinkSlots[i].readIndex;
        w = g_pcbLinkSlots[i].writeIndex;
        for (pending = 0; w != r % 64; r++, pending++) {
        }
        if (g_pcbLinkSlots[i].flags.byte.local == 1) {
            OverlayText(1, 0, i + 2, lbl_80312284, PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                        g_pcbLinkSlots[i].hdr.bytes.head.role, PCB_SLOT_SCENE(&g_pcbLinkSlots[i]), pending);
        } else {
            primary = g_pcbLinkSlots[i].primary;
            if (primary != 0 && (secondary = g_pcbLinkSlots[i].secondary) != 0) {
                closeCount = PcbConn_GetCloseCount(primary);
                portCycle = PcbConn_GetPortCycle(primary);
                secondaryName = PcbConn_GetStateName(secondary);
                OverlayText(1, 0, i + 2, lbl_803122A8, PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                            PcbConn_GetStateName(g_pcbLinkSlots[i].primary), portCycle, closeCount,
                            secondaryName, g_pcbLinkSlots[i].hdr.bytes.head.role,
                            PCB_SLOT_SCENE(&g_pcbLinkSlots[i]), pending, secondary->recvRetries);
            } else {
                OverlayText(1, 0, i + 2, lbl_803122DC, PCB_FLAGS_ID(g_pcbLinkSlots[i].flags, half),
                            PcbConn_GetStateName(primary), primary->portCycle,
                            primary->closeCount, g_pcbLinkSlots[i].secondary);
            }
        }
    }
    OverlayText(1, 0, 7, lbl_80312308, DVDLoad_GetLastReadSec());
    OverlayText(1, 0, 8, lbl_80312320, DVDLoad_GetMaxReadSec());
}

#undef FKTex
#undef PCB_SLOT_SCENE

/* C++ parts. MWCC emits pending weak inline copies (~TexMgr) at the next
 * declaration, so the PCBCommLifecycle declarations follow
 * DrawLinkErrorOverlay. */
C_REGION_END
#pragma cplusplus on
/* ==== PcbDebugOverlay_link.cpp  declarations ==== */
#define TexMgr_SetTexture TexMgr_SetTexture_p22
#define SpriteHandle_DrawSingleLayer SpriteHandle_DrawSingleLayer
#define TextRenderer_Draw fn_801F8A34_p22
#define TextRenderer_GetInstance TextRenderer_GetInstance
#define TexMgr_SetPos fn_801F93EC_p22
#define isJapanese isJapanese
#define g_pcbLinkError g_pcbLinkError
#define lbl_806D3180 lbl_806D3180
#define lbl_806D3184 lbl_806D3184
#define lbl_806D3188 lbl_806D3188
#define lbl_806D318C lbl_806D318C
#define lbl_806D3190 lbl_806D3190
#define lbl_806D3194 lbl_806D3194
#define PCBCheckRecv_rodata_80311E38 ((const unsigned int *)PCBCheckRecv_rodata_80311E38)
/* Link-error screen, 0x8008604C..0x80086170.
 * The shared string pool stays in PcbDebugOverlay.c. A single pool base
 * preserves the original references across this TU boundary.
 * The TexMgr local's empty destructor is inlined away on the normal path;
 * only the unwind action names it.
 */
#include "game/types/TexMgr.h"
typedef TexMgr FKTex;

extern "C" {
extern unsigned char g_pcbLinkError;

extern const float lbl_806D3180;
extern const float lbl_806D3184;
extern const float lbl_806D3188;
extern const float lbl_806D318C;
extern const float lbl_806D3190;
extern const float lbl_806D3194;

extern void TexMgr_SetTexture(FKTex *tex, const char *name, ...);
extern void TexMgr_SetPos(FKTex *tex, float x, float y);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *list, FKTex *tex, int flags);
extern int isJapanese(void);
extern void SpriteHandle_DrawSingleLayer(int arg);

}
#undef TexMgr_SetTexture
#undef SpriteHandle_DrawSingleLayer
#undef TextRenderer_Draw
#undef TextRenderer_GetInstance
#undef TexMgr_SetPos
#undef isJapanese
#undef g_pcbLinkError
#undef lbl_806D3180
#undef lbl_806D3184
#undef lbl_806D3188
#undef lbl_806D318C
#undef lbl_806D3190
#undef lbl_806D3194
#undef PCBCheckRecv_rodata_80311E38
/* ==== PcbDebugOverlay_link.cpp ==== */
#define TexMgr_SetTexture TexMgr_SetTexture_p22
#define SpriteHandle_DrawSingleLayer SpriteHandle_DrawSingleLayer
#define TextRenderer_Draw fn_801F8A34_p22
#define TextRenderer_GetInstance TextRenderer_GetInstance
#define TexMgr_SetPos fn_801F93EC_p22
#define isJapanese isJapanese
#define g_pcbLinkError g_pcbLinkError
#define lbl_806D3180 lbl_806D3180
#define lbl_806D3184 lbl_806D3184
#define lbl_806D3188 lbl_806D3188
#define lbl_806D318C lbl_806D318C
#define lbl_806D3190 lbl_806D3190
#define lbl_806D3194 lbl_806D3194
#define PCBCheckRecv_rodata_80311E38 ((const unsigned int *)PCBCheckRecv_rodata_80311E38)
extern "C" int DrawLinkErrorOverlay(void)
{
    if (g_pcbLinkError == 0) {
        return 0;
    }
    FKTex tex;
    tex.mode = 1;
    tex.color = -1;
    TexMgr_SetPos(&tex, lbl_806D3180, lbl_806D3184);
    if (isJapanese() == 0) {
        TexMgr_SetTexture(&tex, lbl_80312338);
    } else {
        TexMgr_SetTexture(&tex, lbl_80312350);
        TexMgr_SetPos(&tex, lbl_806D3188, lbl_806D3184);
    }
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, 0);
    TexMgr_SetPos(&tex, lbl_806D318C, lbl_806D3190);
    if (isJapanese() == 0) {
        TexMgr_SetTexture(&tex, lbl_8031236C);
    } else {
        TexMgr_SetTexture(&tex, lbl_80312388);
        TexMgr_SetPos(&tex, lbl_806D3194, lbl_806D3190);
    }
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, 0);
    SpriteHandle_DrawSingleLayer(0);
    return 1;
}
#undef TexMgr_SetTexture
#undef SpriteHandle_DrawSingleLayer
#undef TextRenderer_Draw
#undef TextRenderer_GetInstance
#undef TexMgr_SetPos
#undef isJapanese
#undef g_pcbLinkError
#undef lbl_806D3180
#undef lbl_806D3184
#undef lbl_806D3188
#undef lbl_806D318C
#undef lbl_806D3190
#undef lbl_806D3194
#undef PCBCheckRecv_rodata_80311E38
/* ==== PCBCommLifecycle.cpp  declarations ==== */
#define OSGetTick OSGetTick
#define OSGetTime OSGetTime
#define PCBCheck_ProcessLinks PCBCheck_ProcessLinks
#define PCBCheck_StateSet PCBCheck_StateSet_p23
#define PcbConn_Close PcbConn_Close
#define PcbConn_RecycleIfOver PcbConn_RecycleIfOver
#define PcbIdToIp_GetCached PcbIdToIp_GetCached
#define PcbListener_Dtor PcbListener_Dtor
#define PcbListener_TakeAcceptedSocket PcbListener_TakeAcceptedSocket
#define TCPConn_Close TCPConn_Close
#define TCPConn_Init TCPConn_Init
#define TCPListen_Poll TCPListen_Poll
#define g_confirmFlag g_confirmFlag
#define g_gameMode g_gameMode
#define g_isCommHost g_isCommHost
#define g_myPcbId g_myPcbId
#define g_pcbCommEnabled g_pcbCommEnabled
#define g_pcbListener g_pcbListener_p23
#define g_pcbSyncPhasePerPcb g_pcbSyncPhasePerPcb_p23
#define g_pcbSyncReady g_pcbSyncReady
#define g_ringReadIdx g_ringReadIdx
#define g_backupData g_backupData
#define PCBCheckRecv_data_806CEFC8 lbl_806CEFC8_p23
#define PCBCheckRecv_bss_806D1188 lbl_806D1188_p23
#define g_pcbLinkError g_pcbLinkError
#define g_flowTitleActive g_flowTitleActive
#define g_ringWriteIdx lbl_806D11A0_p23
#define g_pcbEntryPressed g_pcbEntryPressed
#define g_pcbCreditChanged g_pcbCreditChanged
#define PCBComm_Init_bss_806D11AC lbl_806D11AC_p23
#define g_localDisplayContext lbl_806D11B0_p23
#define PCBCheckRecv_bss_806D11C0 lbl_806D11C0_p23
#define PCBCheckRecv_bss_806D11C8 lbl_806D11C8_p23
#define lbl_806D3168 lbl_806D3168
#define lbl_806D316C lbl_806D316C
#define memset memset
#define g_out ((TCPConn **)g_pcbOutgoingConns)
#define g_in ((TCPConn **)g_pcbIncomingConns)
#define g_slots ((PcbLinkSlot *)g_pcbLinkSlots)
#define g_ring g_ringBufferBase
#define g_snaps g_pcbHostSnapshots
#define g_pcbSyncTable (*(Sync *)g_pcbSyncTable)
/* Observed PCB storage only. Allocation types are opaque external lifetimes. */

/* TCPConn is a plain C struct here; the connections are allocated with a
 * C++ constructor (PcbConn_MarkDisabled, 0x80087880). */
struct TCPConnObject {
    TCPConn conn;
    TCPConnObject();
};
class LifecycleListener {
public:
    u8 bytes[0x40];
    LifecycleListener();
};
struct Sync {
    u8 scenes[4];
    u8 roles[4];
    float timers[4];
    u8 ready;
    u8 tail[3];
};
extern "C" {
extern BackupData g_backupData;
extern u8 g_pcbCommEnabled, g_pcbLinkError, g_pcbSyncReady;
extern u8 PCBCheckRecv_data_806CEFC8, g_flowTitleActive, g_confirmFlag, PCBComm_Init_bss_806D11AC;
extern u8 g_isCommHost;
extern int g_gameMode, g_myPcbId, g_ringReadIdx, g_ringWriteIdx;
extern u32 PCBCheckRecv_bss_806D1188, g_pcbEntryPressed, g_pcbCreditChanged;
extern void *g_localDisplayContext;
extern LifecycleListener *g_pcbListener;
extern float PCBCheckRecv_bss_806D11C0[2];
extern long long PCBCheckRecv_bss_806D11C8;
extern signed char g_pcbSyncPhasePerPcb[4];
extern const float lbl_806D3168, lbl_806D316C, lbl_806D3198;
long long OSGetTime(void);
u8 TCPListen_Poll(LifecycleListener *, u8);
u32 PcbIdToIp_GetCached(int);
void TCPConn_Close(TCPConn *);
void TCPConn_Init(TCPConn *, int, int, u32);
int PcbListener_TakeAcceptedSocket(LifecycleListener *);
int PcbConn_RecycleIfOver(TCPConn *);
int PCBCheck_StateSet(LifecycleListener *);
int PCBCheck_ProcessLinks(void);
int PCBComm_UpdateSyncPhase1(void);
int PCBComm_UpdateSyncPhase5(void);
int PCBComm_ComputeSyncState(void);
int PCBComm_SendToAllPeers(void);
int PCBCheck_RecvLinkData(u8);
TCPConn *PcbConn_Close(TCPConn *, short);
LifecycleListener *PcbListener_Dtor(LifecycleListener *, short);
void *memset(void *, int, unsigned long);
void *memcpy(void *, const void *, unsigned long);
}
#include "game/types/ScopedTimer.h"

static inline int SlotId(PcbLinkSlot *slot) { return PCB_FLAGS16_ID(slot->flags.value); }
static inline void SetSlotId(PcbLinkSlot *slot, int id) {
    PCB_FLAGS_SET_ID(slot->flags, half, id);
}
static inline void ClearPackets(PcbLinkSlot *slot) {
    u8 *cursor;
    int count = 0;
    cursor = (u8 *)slot;
    do {
        memset(cursor + 0x2C, 0, 0x28);
        ++count;
        cursor += 0x28;
    } while (count < 64);
}
static inline void ClearRing(u8 *&cursor) {
    int count = 0;
    do {
        memset(cursor, 0, 0xDC);
        ++count;
        cursor += 0xDC;
    } while (count < 64);
}
static inline void ResetScratch(PcbLinkSlot *slot, int index) {
    if (index >= 0 && index < 4) {
        if (slot->flags.byte.local == 1) { slot->readIndex = 0; slot->writeIndex = 2; }
        else { slot->readIndex = 0; slot->writeIndex = 1; }
        memset(slot, 0, 0x2C);
        ClearPackets(slot);
    }
}

static inline void CopySyncHeader(Sync *sync, const PcbLinkSlot *slots, int index)
{
    sync->scenes[index] = PCB_HDR_SCENE(slots[index].hdr.word);
    sync->roles[index] = slots[index].hdr.bytes.head.role;
}

static inline void CopyHostSnapshot(u8 *snapshots, int next) {
    u8 *src = snapshots;
    u8 *dst = src;
    src += next * 0x1C;
    memcpy(dst, src, 0x1C);
}
#undef OSGetTick
#undef OSGetTime
#undef PCBCheck_ProcessLinks
#undef PCBCheck_StateSet
#undef PcbConn_Close
#undef PcbConn_RecycleIfOver
#undef PcbIdToIp_GetCached
#undef PcbListener_Dtor
#undef PcbListener_TakeAcceptedSocket
#undef TCPConn_Close
#undef TCPConn_Init
#undef TCPListen_Poll
#undef g_confirmFlag
#undef g_gameMode
#undef g_isCommHost
#undef g_myPcbId
#undef g_pcbCommEnabled
#undef g_pcbListener
#undef g_pcbSyncPhasePerPcb
#undef g_pcbSyncReady
#undef g_ringReadIdx
#undef g_backupData
#undef PCBCheckRecv_data_806CEFC8
#undef PCBCheckRecv_bss_806D1188
#undef g_pcbLinkError
#undef g_flowTitleActive
#undef g_ringWriteIdx
#undef g_pcbEntryPressed
#undef g_pcbCreditChanged
#undef PCBComm_Init_bss_806D11AC
#undef g_localDisplayContext
#undef PCBCheckRecv_bss_806D11C0
#undef PCBCheckRecv_bss_806D11C8
#undef lbl_806D3168
#undef lbl_806D316C
#undef memset
#undef g_in
#undef g_out
#undef g_pcbSyncTable
#undef g_ring
#undef g_slots
#undef g_snaps
/* ==== PCBCommLifecycle.cpp ==== */
#define OSGetTick OSGetTick
#define OSGetTime OSGetTime
#define PCBCheck_ProcessLinks PCBCheck_ProcessLinks
#define PCBCheck_StateSet PCBCheck_StateSet_p23
#define PcbConn_Close PcbConn_Close
#define PcbConn_RecycleIfOver PcbConn_RecycleIfOver
#define PcbIdToIp_GetCached PcbIdToIp_GetCached
#define PcbListener_Dtor PcbListener_Dtor
#define PcbListener_TakeAcceptedSocket PcbListener_TakeAcceptedSocket
#define TCPConn_Close TCPConn_Close
#define TCPConn_Init TCPConn_Init
#define TCPListen_Poll TCPListen_Poll
#define g_confirmFlag g_confirmFlag
#define g_gameMode g_gameMode
#define g_isCommHost g_isCommHost
#define g_myPcbId g_myPcbId
#define g_pcbCommEnabled g_pcbCommEnabled
#define g_pcbListener g_pcbListener_p23
#define g_pcbSyncPhasePerPcb g_pcbSyncPhasePerPcb_p23
#define g_pcbSyncReady g_pcbSyncReady
#define g_ringReadIdx g_ringReadIdx
#define g_backupData g_backupData
#define PCBCheckRecv_data_806CEFC8 lbl_806CEFC8_p23
#define PCBCheckRecv_bss_806D1188 lbl_806D1188_p23
#define g_pcbLinkError g_pcbLinkError
#define g_flowTitleActive g_flowTitleActive
#define g_ringWriteIdx lbl_806D11A0_p23
#define g_pcbEntryPressed g_pcbEntryPressed
#define g_pcbCreditChanged g_pcbCreditChanged
#define PCBComm_Init_bss_806D11AC lbl_806D11AC_p23
#define g_localDisplayContext lbl_806D11B0_p23
#define PCBCheckRecv_bss_806D11C0 lbl_806D11C0_p23
#define PCBCheckRecv_bss_806D11C8 lbl_806D11C8_p23
#define lbl_806D3168 lbl_806D3168
#define lbl_806D316C lbl_806D316C
#define memset memset
#define g_out ((TCPConn **)g_pcbOutgoingConns)
#define g_in ((TCPConn **)g_pcbIncomingConns)
#define g_slots ((PcbLinkSlot *)g_pcbLinkSlots)
#define g_ring g_ringBufferBase
#define g_snaps g_pcbHostSnapshots
#define g_pcbSyncTable (*(Sync *)g_pcbSyncTable)
extern "C" int PCBComm_Process(u8 receive, u8 send)
{
    if (g_pcbCommEnabled == 0) return 0;
    if (g_pcbLinkError == 1) return 0;
    PcbLinkSlot *slots;
    signed char *phases;
    Sync *sync;
    int i;
    u8 update = 0;
    u32 tick = OSGetTick();
    if (g_gameMode == 2 ||
        (tick - PCBCheckRecv_bss_806D1188) / ((*(u32 *)0x800000F8 / 4) / 1000) >= 15) {
        update = 1;
        PCBCheckRecv_bss_806D1188 = tick;
    }
    ScopedTimer timer(38);
    if (update) {
        u32 address;
        u8 accepted = 0;
        int off;
        if (g_pcbCommEnabled != 0 && g_pcbListener != 0 &&
            TCPListen_Poll(g_pcbListener, 0) == 1) {
            slots = g_slots;
            address = *(u32 *)(g_pcbListener->bytes + 0x34);
            PcbLinkSlot *slot = slots;
            for (i = 0; i < 4; ++i, ++slot) {
                if (slot->flags.byte.local != 1 && address == PcbIdToIp_GetCached(SlotId(slot))) {
                    off = i * sizeof(PcbLinkSlot);
                    PcbLinkSlot *sel = (PcbLinkSlot *)((u8 *)&g_slots[0].secondary + off);
                    if (*(TCPConn **)sel != 0) TCPConn_Close(*(TCPConn **)sel);
                    *(TCPConn **)sel = g_in[i];
                    int socket = PcbListener_TakeAcceptedSocket(g_pcbListener);
                    TCPConn_Init(*(TCPConn **)sel, PCB_FLAGS_ID(*(PcbLinkFlags *)((u8 *)g_slots + 0xa34 + off), half), socket, 1);
                    accepted = 1;
                    break;
                }
            }
            if (accepted) {
                for (i = 0; i < 4; ++i, ++slots) {
                    if (slots->primary != 0) PcbConn_RecycleIfOver(slots->primary);
                }
            }
            PCBCheck_StateSet(g_pcbListener);
        }
        PCBCheck_ProcessLinks();
        if (g_pcbSyncReady != 0) {
            slots = g_slots;
            sync = &g_pcbSyncTable;
            CopySyncHeader(sync, slots, 0);
            /* fakematch (schedule): materialize zero before the phase-table address.
             * natural: initialize phases once and loop from slot zero. */
            *(phases = g_pcbSyncPhasePerPcb) = 0;
            for (i = 1; i < 4; ++i) {
                CopySyncHeader(sync, slots, i);
                phases[i] = 0;
            }
            PCBComm_UpdateSyncPhase1();
            PCBComm_UpdateSyncPhase5();
            signed char *phase = phases;
            u8 *scenePtr = sync->scenes;
            u8 *timerPtr = (u8 *)sync;
            for (i = 0; i < 4; ++i, ++phase, ++scenePtr, timerPtr += sizeof(float)) {
                if (*phase == 0) {
                    if (*scenePtr < 45) *(float *)(timerPtr + 8) = lbl_806D316C;
                    else *(float *)(timerPtr + 8) = lbl_806D3168;
                }
            }
            g_pcbSyncTable.ready = 1;
            PcbLinkSlot *cursor = slots;
            for (i = 0; i < 4; ++i, ++cursor) {
                if (PCB_HDR_SCENE(cursor->hdr.word) != 0 && PCB_HDR_SCENE(cursor->hdr.word) < 7 && cursor->hdr.bytes.head.role == 0 && PCB_HDR_SCENE(cursor->hdr.word) == 3) {
                    g_pcbSyncTable.ready = 0;
                    break;
                }
            }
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
        for (int n = 0; n < 1; n++) CopyHostSnapshot(g_snaps[0], n + 1);
    }
    return 1;
}

extern "C" int PcbComm_Shutdown(void)
{
    if (g_pcbCommEnabled == 0) return 0;
    PcbLinkSlot *slot = g_slots;
    TCPConn **outgoing = g_out;
    TCPConn **incoming = g_in;
    int i;
    for (i = 0; i < 4; ++i, ++slot, ++outgoing, ++incoming) {
        if (slot->primary != 0) TCPConn_Close(slot->primary);
        if (slot->secondary != 0) TCPConn_Close(slot->secondary);
        PcbConn_Close(*outgoing, 1);
        PcbConn_Close(*incoming, 1);
        slot->primary = 0;
        slot->secondary = 0;
        *outgoing = 0;
        *incoming = 0;
    }
    PcbListener_Dtor(g_pcbListener, 1);
    g_pcbListener = 0;
    g_pcbCommEnabled = 0;
    return 1;
}

extern "C" int PCBComm_Init(void)
{
    if (g_pcbCommEnabled == 1) return 0;
    int myId = (signed char)g_backupData.cabinet;
    g_pcbCommEnabled = 1;
    g_pcbLinkError = 0;
    g_pcbSyncReady = 0;
    PCBCheckRecv_data_806CEFC8 = 1;
    g_flowTitleActive = 0;
    g_confirmFlag = 0;
    g_myPcbId = myId;
    g_pcbListener = new LifecycleListener;
    g_localDisplayContext = 0;
    g_pcbEntryPressed = 0;
    g_pcbCreditChanged = 0;
    PCBComm_Init_bss_806D11AC = 0;
    PCBCheckRecv_bss_806D1188 = OSGetTick();
    PCBCheckRecv_bss_806D11C0[0] = lbl_806D316C;
    PCBCheckRecv_bss_806D11C0[1] = lbl_806D3168;
    PCBCheckRecv_bss_806D11C8 = OSGetTime();
    TCPConn **outgoing = g_out;
    TCPConn **incoming = g_in;
    PcbLinkSlot *slot = g_slots;
    int i;
    for (i = 0; i < 4; ++i, ++outgoing, ++incoming, ++slot) {
        if (i == g_myPcbId - 1) { *outgoing = 0; *incoming = 0; }
        else { *outgoing = (TCPConn *)new TCPConnObject; *incoming = (TCPConn *)new TCPConnObject; }
        if (i >= 0 && i < 4) {
            int id = i + 1;
            SetSlotId(slot, id);
            slot->flags.byte.sendUp = 0;
            slot->flags.byte.recvUp = 0;
            slot->timeout = 0;
            slot->flags.byte.blocks = 0;
            slot->flags.byte.cardPending = 0;
            slot->flags.byte.received = 1;
            int sid = SlotId(slot);
            if (sid == g_myPcbId) {
                slot->flags.byte.local = 1;
                slot->primary = 0;
                slot->secondary = 0;
            } else {
                slot->flags.byte.local = 0;
                slot->primary = g_out[id - 1];
                slot->secondary = 0;
                TCPConn_Close(slot->primary);
                TCPConn_Init(slot->primary, i + 1, -1, 0);
            }
            ResetScratch(slot, i);
        }
    }
    u8 *ring;
    g_ringWriteIdx = 1;
    g_ringReadIdx = 0;
    ring = g_ring[0];
    ClearRing(ring);
    memset(&g_pcbSyncTable, 0, 0x1C);
    return 1;
}
#undef OSGetTick
#undef OSGetTime
#undef PCBCheck_ProcessLinks
#undef PCBCheck_StateSet
#undef PcbConn_Close
#undef PcbConn_RecycleIfOver
#undef PcbIdToIp_GetCached
#undef PcbListener_Dtor
#undef PcbListener_TakeAcceptedSocket
#undef TCPConn_Close
#undef TCPConn_Init
#undef TCPListen_Poll
#undef g_confirmFlag
#undef g_gameMode
#undef g_isCommHost
#undef g_myPcbId
#undef g_pcbCommEnabled
#undef g_pcbListener
#undef g_pcbSyncPhasePerPcb
#undef g_pcbSyncReady
#undef g_ringReadIdx
#undef g_backupData
#undef PCBCheckRecv_data_806CEFC8
#undef PCBCheckRecv_bss_806D1188
#undef g_pcbLinkError
#undef g_flowTitleActive
#undef g_ringWriteIdx
#undef g_pcbEntryPressed
#undef g_pcbCreditChanged
#undef PCBComm_Init_bss_806D11AC
#undef g_localDisplayContext
#undef PCBCheckRecv_bss_806D11C0
#undef PCBCheckRecv_bss_806D11C8
#undef lbl_806D3168
#undef lbl_806D316C
#undef memset
#undef g_in
#undef g_out
#undef g_pcbSyncTable
#undef g_ring
#undef g_slots
#undef g_snaps
#pragma pop

