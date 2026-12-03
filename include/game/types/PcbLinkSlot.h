#ifndef GAME_TYPES_PCBLINKSLOT_H
#define GAME_TYPES_PCBLINKSLOT_H

#include "game/types/bitfields.h"

/* A TCP connection of the cabinet link (TCPConn_*). Only observed fields. */
typedef struct TCPConn {
    unsigned char pad_00[0xC];
    int state;       /* 0: closed, 6: established (PCBCheck_ProcessLinks) */
    unsigned char pad_10[0x10];
    int recvRetries; /* the retry count TCPConnRecv uses */
    unsigned char pad_24[0x10];
    int portCycle;
    int closeCount;
    unsigned char pad_3C[0x24];
} TCPConn; /* 0x60: PCBComm_Init allocates one per peer and direction */

/* The four bytes every cabinet sends first (PCBComm_BuildBroadcastSlot
 * fills them; PCBCommBroadcast.c names the same bits). */
typedef struct PcbHeadByte {
    BITFIELDS5(unsigned char active:1, unsigned char role:3, unsigned char commHost:1 /* g_isCommHost */, unsigned char flag2:1, unsigned char low:2)
} PcbHeadByte;
typedef struct PcbStateByte {
    BITFIELDS8(unsigned char sceneLow:1, unsigned char raceEnded:1, unsigned char flag5:1, unsigned char unused4:1,
               unsigned char active:1, unsigned char scratch:1 /* lbl_806D11A4 */, unsigned char scratchNext:1 /* lbl_806D11A8 */, unsigned char flag0:1)
} PcbStateByte;
typedef struct PcbStatusByte {
    BITFIELDS8(unsigned char cardUse:1, unsigned char card:1, unsigned char confirmed:1, unsigned char cardRw:1,
               unsigned char unused3:1, unsigned char flag2:1, unsigned char pcbHost:1 /* g_isPcbHost */, unsigned char vsBonus:1)
} PcbStatusByte;
/* word: the scene sits in bits 22..15 (PCB_HDR_SCENE in pcb_link.h). */
typedef union PcbLinkHeader {
    unsigned int word;
    struct { PcbHeadByte head; unsigned char second; PcbStateByte state; PcbStatusByte status; } bytes;
} PcbLinkHeader;

/* The 0x28 bytes after the header word (PCBCommBroadcast.c's BroadcastSlot
 * names them all; only the bytes the sync code reads are spelled out). */
typedef struct PcbLinkInfo {
    unsigned char display; /* character << 4 | display buffer index */
    struct { BITFIELDS2(unsigned char round:7 /* lbl_806CF12C */, unsigned char reverse:1 /* g_reverseRoundFlag */) } round;
    unsigned char classes; /* mode:2, cc:2 (g_ccClass), allCleared:1, kart:2, low:1 */
    unsigned char rest[0x25];
} PcbLinkInfo;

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

/* One cabinet's link slot (PCBCheckRecv_bss_805A6154[4]): the received
 * header, a ring of 64 input samples and the two connections to that cabinet. */
typedef struct PcbLinkSlot {
    PcbLinkHeader hdr;
    PcbLinkInfo info;
    unsigned char samples[64][0x28];
    TCPConn *primary;   /* we send on it */
    TCPConn *secondary; /* we receive on it */
    PcbLinkFlags flags; /* local: this cabinet's own slot */
    short timeout;
    signed char readIndex;
    signed char writeIndex;
    unsigned char pad_A3A[2];
} PcbLinkSlot;

#endif /* GAME_TYPES_PCBLINKSLOT_H */
