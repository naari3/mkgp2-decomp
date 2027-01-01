#ifndef GAME_TYPES_PCBLINKSLOT_H
#define GAME_TYPES_PCBLINKSLOT_H

#include "game/PCBCheck.h"

#include "game/types/bitfields.h"
#include "game/TCPConn.h"

/* What the host tells the linked cabinets of where it is: they start the
 * menu's and the race's music by it. */
enum LinkPhase {
    LINKPHASE_MENU = 1,
    LINKPHASE_RACE = 3,
    LINKPHASE_FINAL_LAP = 4
};

/* The four bytes every cabinet sends first (PCBComm_BuildBroadcastSlot
 * fills them). */
struct PcbHeadByte {
    BITFIELDS5(unsigned char active:1, unsigned char role:3, unsigned char commHost:1 /* g_isCommHost */, unsigned char flag2:1 /* g_pcbSendHeadFlag2: always 0, never read */, unsigned char low:2)
};
struct PcbStateByte {
    BITFIELDS8(unsigned char sceneLow:1, unsigned char raceEnded:1, unsigned char loadDone:1 /* g_battleLoadDone; nothing reads it */, unsigned char unused4:1,
               unsigned char active:1, unsigned char entryPressed:1 /* g_pcbEntryPressed */, unsigned char creditChanged:1 /* g_pcbCreditChanged */, unsigned char flag0:1 /* g_pcbSendStateFlag0: always 0, never read */)
};
struct PcbStatusByte {
    BITFIELDS8(unsigned char cardUse:1, unsigned char camera:1 /* g_playerData.camera != 0 */, unsigned char confirmed:1 /* g_confirmFlag and the camera available and on */, unsigned char cardRw:1,
               unsigned char unused3:1, unsigned char flag2:1 /* g_pcbSendStatusFlag2: always 0, never read */, unsigned char inEntry:1 /* g_pcbWaitingInEntry */, unsigned char vsBonus:1)
};
/* word: the scene sits in bits 22..15 (PCB_HDR_SCENE in pcb_link.h). */
typedef union PcbLinkHeader {
    unsigned int word;
    struct { BITFIELDS3(unsigned int upper:9, unsigned int scene:8, unsigned int lower:15) } fields;
    struct { PcbHeadByte head; unsigned char second; PcbStateByte state; PcbStatusByte status; } bytes;
} PcbLinkHeader;

/* The 0x28 bytes after the header word, as PCBComm_BuildBroadcastSlot fills
 * them. Offsets are from the slot.
 * classes.half.frame crosses a byte: read it with PCB_SLOT_FRAME. */
struct PcbLinkInfo {
    /* 0x04 */ struct { BITFIELDS2(unsigned char character:4 /* g_characterId */, unsigned char screen:4 /* display buffer index */) } display;
    /* 0x05 */ struct { BITFIELDS2(unsigned char track:7 /* g_courseSelection: the course this cabinet votes for */, unsigned char reverse:1 /* g_reverseRoundFlag */) } course;
    /* 0x06 */ union {
        struct {
            BITFIELDS5(unsigned char mode:2, unsigned char cc:2 /* g_ccClass */, unsigned char allCleared:1, unsigned char kart:2 /* g_kartVariant, enum KartType */, unsigned char low:1)
            unsigned char second;
        } bytes;
        struct { BITFIELDS3(unsigned short upper:7, unsigned short frame:4 /* g_namCamFrameChoice */, unsigned short low:5) } half;
    } classes;
    /* 0x08 */ unsigned char pad_08[4];
    /* 0x0C */ float value;  /* g_pcbSendInfoValue: always 0, never read */
    /* 0x10 */ unsigned short items[3]; /* g_roundItemChoices */
    /* 0x16 */ unsigned short name[6];
    /* 0x22 */ unsigned short wins;
    /* 0x24 */ unsigned short losses;
    /* 0x26 */ unsigned char title[3]; /* clRankLog::GetTitleName arguments */
};

/* The slot flags at 0xA34: byte view, and the 16-bit view the cabinet id
 * spans (PCB_FLAGS_ID / PCB_FLAGS16_ID in pcb_link.h).
 *   sendUp / recvUp: the primary / secondary connection is established
 *   cardPending: send this cabinet our card (PCBComm_PackAndTriggerCardSnapshot)
 *   received: a packet came in since the last send (SendToAllPeers waits on it)
 *   blocks: display-context blocks still to send (message 3) */
typedef union PcbLinkFlags {
    unsigned short value;
    struct {
        BITFIELDS7(unsigned char local:1, unsigned char reserved6:1, unsigned char sendUp:1, unsigned char recvUp:1, unsigned char cardPending:1, unsigned char received:1, unsigned char idHigh:2)
        BITFIELDS2(unsigned char idLow:1, unsigned char blocks:7)
    } byte;
    struct { BITFIELDS4(unsigned short local:1, unsigned short upper:5, unsigned short id:3, unsigned short blocks:7) } half;
} PcbLinkFlags;

/* The 0x1C-byte sync snapshot (message 4): PCBComm_ComputeSyncState fills
 * the host's outgoing one (g_pcbHostSnapshots[1], SyncSlot_GetHostSend),
 * every cabinet reads the received one (g_pcbHostSnapshots[0],
 * SyncSlot_GetRecv). choice.half.track crosses a byte: PCB_CHOICE_TRACK. */
struct PcbSyncSnapshot {
    /* 0x00 */ union {
        unsigned short value;
        struct { BITFIELDS3(unsigned short upper:5, unsigned short track:7, unsigned short lower:4) } half;
        struct { BITFIELDS2(unsigned char phase:5 /* enum LinkPhase */, unsigned char trackHigh:3) BITFIELDS4(unsigned char upper:4, unsigned char reverse:1 /* the course vote */, unsigned char cc:2 /* enum CcClass, the class vote */, unsigned char lower:1) } bytes;
    } choice;
    /* 0x02 */ struct { BITFIELDS2(unsigned char ready:1 /* race start */, unsigned char rest:7) } start;
    /* 0x03 */ unsigned char pad_03;
    /* 0x04 */ int commonItem;
    /* 0x08 */ unsigned char scene;
    /* 0x09 */ signed char position[4];
    /* 0x0D */ unsigned char pad_0D[4];
    /* 0x11 */ signed char unwritten[4]; /* one per cabinet: no code writes it, so always 0 (seen 0 in a linked race of the running game). clGameBattle copies it to g_vsPeerLap, which nothing reads; clEzNamCam2 reads it as the icon row */
    /* 0x15 */ signed char randomCharacter[2];
    /* 0x17 */ unsigned char pad_17;
    /* 0x18 */ short voiceId; /* the host's time-attack voice, -1: none (RaceVoice) */
    /* 0x1A */ unsigned char sequence;
    /* 0x1B */ unsigned char randomSeed;
};

/* Cabinets of a versus link (g_myPcbId 1..4). */
enum { LINK_PCBS = 4 };

/* One cabinet's link slot (g_pcbLinkSlots[LINK_PCBS]): the received
 * header, a ring of 64 input samples and the two connections to that cabinet. */
struct PcbLinkSlot {
    PcbLinkHeader hdr;
    PcbLinkInfo info;
    unsigned char samples[64][0x28];
    TCPConn *primary;   /* we send on it */
    TCPConn *secondary; /* we receive on it */
    PcbLinkFlags flags; /* local: this cabinet's own slot */
    short timeout;
    signed char readIndex;
    signed char writeIndex;
    void ClearSlotData(int index);
    void InitSlot(int i);
    void ResetScratchSlot(int index);
};

extern "C" {
extern PcbLinkSlot g_pcbLinkSlots[LINK_PCBS]; /* one per cabinet, PCBCheck.cpp */
}

#endif /* GAME_TYPES_PCBLINKSLOT_H */
