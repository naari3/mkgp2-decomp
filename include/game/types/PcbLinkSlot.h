#ifndef GAME_TYPES_PCBLINKSLOT_H
#define GAME_TYPES_PCBLINKSLOT_H

#include "game/types/bitfields.h"
#include "game/types/PcbConnState.h"
#include "triforce/acsocket.h"

/* A TCP connection of the cabinet link (PcbConn.cpp). 0x60 bytes:
 * PCBComm_Init allocates one per peer and direction. */
/* TCPConn::mode: the connecting side only sends (PollSend and the
 * send queue), the listening side, made from an accepted socket, only
 * receives (PollRecv, ConsumeRxMessage). */
enum TCPConnMode {
    TCPCONN_SEND = 0,
    TCPCONN_RECV = 1
};

struct TCPConn {
    /* 0x00 */ int socket;
    /* 0x04 */ int retry;        /* failed closesocket calls */
    /* 0x08 */ int mode;         /* TCPConnMode */
    /* 0x0C */ int state;        /* PcbConnState */
    /* 0x10 */ int countdown;
    /* 0x14 */ int channel;      /* peer PCB id */
    /* 0x18 */ int connectPhase;
    /* 0x1C */ int unused1C;     /* set to 1 when a link comes up, never read */
    /* 0x20 */ int recvRetries;  /* the retry count TCPConnRecv uses */
    /* 0x24 */ int readPosition;       /* receive ring */
    /* 0x28 */ int recvWritePosition;
    /* 0x2C */ int sendWritePosition;  /* send queue */
    /* 0x30 */ int headerPosition;     /* the message being built */
    /* 0x34 */ int portCycle;    /* port 5000 + portCycle, counted down from 8 */
    /* 0x38 */ int closeCount;   /* 16 closes give up */
    /* 0x3C */ unsigned char cycleEnabled;
    /* 0x3D */ unsigned char headerActive;
    /* 0x3E */ unsigned char active;
    /* 0x3F */ unsigned char pad_3F;
    /* 0x40 */ unsigned char *buffer;
    /* 0x44 */ int bufferSize;
    /* 0x48 */ void *ioBuffer;  /* the socket library's receive / send buffer */
    /* 0x4C */ unsigned char sendPending;
    /* 0x4D */ unsigned char recvPending;
    /* 0x4E */ unsigned char pad_4E[2];
    /* 0x50 */ AcSockAddrIn address;  /* the peer's, port 5000 + portCycle */

    TCPConn();
    ~TCPConn();
    const char *GetStateName();
    int PollRecvComplete();
    int PollRecv();
    int TryReceiveAck();
    int PollSend();
    unsigned char ConsumeRxMessage();
    unsigned short PeekRxMessage(unsigned short *out_msgType, unsigned char **out_payload);
    int EnqueueMessage(unsigned short type, unsigned short length, const void *source);
    int RecycleIfOver();
    int Reset();
    unsigned char Poll(unsigned char tick);
    void Close();
    void Init(int channel, int socket, int mode);

private:
    unsigned char PollConnect(); /* the steps of Poll */
    unsigned char PollClose();
    unsigned char PollOpen();
    void ResetTransfer();
    unsigned short *PeekHeader();
    void CloseSocket();

public:
    int GetPortCycle() const { return portCycle; }
    int GetCloseCount() const { return closeCount; }
};

/* The four bytes every cabinet sends first (PCBComm_BuildBroadcastSlot
 * fills them). */
typedef struct PcbHeadByte {
    BITFIELDS5(unsigned char active:1, unsigned char role:3, unsigned char commHost:1 /* g_isCommHost */, unsigned char flag2:1, unsigned char low:2)
} PcbHeadByte;
typedef struct PcbStateByte {
    BITFIELDS8(unsigned char sceneLow:1, unsigned char raceEnded:1, unsigned char flag5:1, unsigned char unused4:1,
               unsigned char active:1, unsigned char entryPressed:1 /* g_pcbEntryPressed */, unsigned char creditChanged:1 /* g_pcbCreditChanged */, unsigned char flag0:1)
} PcbStateByte;
typedef struct PcbStatusByte {
    BITFIELDS8(unsigned char cardUse:1, unsigned char camera:1 /* g_playerData.camera != 0 */, unsigned char confirmed:1 /* g_confirmFlag and the camera available and on */, unsigned char cardRw:1,
               unsigned char unused3:1, unsigned char flag2:1, unsigned char pcbHost:1 /* g_isPcbHost */, unsigned char vsBonus:1)
} PcbStatusByte;
/* word: the scene sits in bits 22..15 (PCB_HDR_SCENE in pcb_link.h). */
typedef union PcbLinkHeader {
    unsigned int word;
    struct { BITFIELDS3(unsigned int upper:9, unsigned int scene:8, unsigned int lower:15) } fields;
    struct { PcbHeadByte head; unsigned char second; PcbStateByte state; PcbStatusByte status; } bytes;
} PcbLinkHeader;

/* The 0x28 bytes after the header word, as PCBComm_BuildBroadcastSlot fills
 * them. Offsets are from the slot.
 * classes.half.wins crosses a byte: read it with PCB_SLOT_WINS. */
typedef struct PcbLinkInfo {
    /* 0x04 */ struct { BITFIELDS2(unsigned char character:4 /* g_characterId */, unsigned char screen:4 /* display buffer index */) } display;
    /* 0x05 */ struct { BITFIELDS2(unsigned char round:7 /* g_syncCupId */, unsigned char reverse:1 /* g_reverseRoundFlag */) } round;
    /* 0x06 */ union {
        struct {
            BITFIELDS5(unsigned char mode:2, unsigned char cc:2 /* g_ccClass */, unsigned char allCleared:1, unsigned char kart:2 /* g_kartVariant, enum KartType */, unsigned char low:1)
            unsigned char second;
        } bytes;
        struct { BITFIELDS3(unsigned short upper:7, unsigned short wins:4 /* g_consecutiveWinsTier */, unsigned short low:5) } half;
    } classes;
    /* 0x08 */ unsigned char pad_08[4];
    /* 0x0C */ float value;
    /* 0x10 */ unsigned short items[3]; /* g_roundItemChoices */
    /* 0x16 */ unsigned short name[6];
    /* 0x22 */ unsigned short wins;
    /* 0x24 */ unsigned short losses;
    /* 0x26 */ unsigned char title[3]; /* clRankLog::GetTitleName arguments */
    /* 0x29 */ unsigned char pad_29[3];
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

/* The 0x1C-byte sync snapshot (message 4): PCBComm_ComputeSyncState fills
 * the host's outgoing one (g_pcbHostSnapshots[1], SyncSlot_GetHostSend),
 * every cabinet reads the received one (g_pcbHostSnapshots[0],
 * SyncSlot_GetRecv). choice.half.track crosses a byte: PCB_CHOICE_TRACK. */
typedef struct PcbSyncSnapshot {
    /* 0x00 */ union {
        unsigned short value;
        struct { BITFIELDS3(unsigned short upper:5, unsigned short track:7, unsigned short lower:4) } half;
        struct { BITFIELDS2(unsigned char phase:5 /* of a race; menus: 1 */, unsigned char trackHigh:3) BITFIELDS4(unsigned char upper:4, unsigned char reverse:1 /* the course vote */, unsigned char cc:2 /* enum CcClass, the class vote */, unsigned char lower:1) } bytes;
    } choice;
    /* 0x02 */ struct { BITFIELDS2(unsigned char ready:1 /* race start */, unsigned char rest:7) } start;
    /* 0x03 */ unsigned char pad_03;
    /* 0x04 */ int commonItem;
    /* 0x08 */ unsigned char scene;
    /* 0x09 */ unsigned char position[4];
    /* 0x0D */ unsigned char pad_0D[8];
    /* 0x15 */ unsigned char randomCharacter[2];
    /* 0x17 */ unsigned char pad_17;
    /* 0x18 */ short voiceId; /* the host's time-attack voice, -1: none (RaceVoice) */
    /* 0x1A */ unsigned char sequence;
    /* 0x1B */ unsigned char randomSeed;
} PcbSyncSnapshot;

/* Cabinets of a versus link (g_myPcbId 1..4). */
enum { LINK_PCBS = 4 };

/* One cabinet's link slot (g_pcbLinkSlots[LINK_PCBS]): the received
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
    void ClearSlotData(int index);
    void InitSlot(int i);
    void ResetScratchSlot(int index);
} PcbLinkSlot;

extern "C" {
extern PcbLinkSlot g_pcbLinkSlots[LINK_PCBS]; /* one per cabinet, PCBCheck.cpp */
PcbLinkSlot *PcbSlot_GetByIndex(int index);
PcbSyncSnapshot *SyncSlot_GetRecv(void);
}

#endif /* GAME_TYPES_PCBLINKSLOT_H */
