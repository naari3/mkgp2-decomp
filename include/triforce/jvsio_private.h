#ifndef TRIFORCE_JVSIO_PRIVATE_H
#define TRIFORCE_JVSIO_PRIVATE_H
/* Triforce JVS I/O over SI channel 0. */
#include <dolphin.h>

/* JvsRing::state */
enum {
    JVSRING_OK = 0,         /* receiving */
    JVSRING_OVERRUN = 1,    /* a byte came with the ring full: JvsRing_Count
                               empties it and reports 0xFFFF once */
    JVSRING_UNSET = 0x80    /* no ring yet (JvsIo_Init, before JvsRing_Init) */
};

typedef struct JvsRing {
    /* 0x0 */ u16 size;
    /* 0x2 */ u16 rd;
    /* 0x4 */ u16 wr;
    /* 0x8 */ u8* buf;
    /* 0xC */ u8 state; /* JVSRING_* */
    /* 0xD */ u8 uartStat0; /* reply 0x23 / 0x24 (BaseReq_UartStatus) */
    /* 0xE */ u8 uartStat1;
    /* 0xF */ u8 uartStat2;
} JvsRing;

typedef struct JvsReq {
    /* 0x00 */ u8 n;
    /* 0x01 */ u8 response[0x80];
    /* 0x81 */ u8 cmd[0x20];
    /* 0xA1 */ u8 rlen[0x20];
    /* 0xC1 */ u8 padC1[3];
    /* 0xC4 */ u8* reply[0x20];
} JvsReq;

typedef struct JvsNode {
    /* 0x00 */ u8 ident;      /* 0x10 I/O identification string (to 0x65) */
    /* 0x01 */ u8 pad1[0x65 - 0x1];
    /* 0x65 */ u8 features[0x41]; /* 0x14 feature check reply, 4 bytes per function */
    /* 0xA6 */ u8 cmdRev;
    /* 0xA7 */ u8 jvsRev;
    /* 0xA8 */ u8 commVer;
    /* 0xAC */ void* sw;
    /* 0xB0 */ void* coin;
    /* 0xB4 */ void* analog;
    /* 0xB8 */ void* rotary;
    u8 keycode;
    u8 padBD[3];
    void* screenPosData;
    void* miscSwData;
    u8 padC8[4];
    /* 0xCC */ u8 players;
    /* 0xCD */ u8 swBits;
    /* 0xCE */ u8 coinSlots;
    /* 0xCF */ u8 analogCh;
    /* 0xD0 */ u8 analogBits;
    /* 0xD1 */ u8 rotaryCh;
    /* 0xD2 */ u8 keycodeIn;
    /* 0xD3 */ u8 screenPosXBits;
    /* 0xD4 */ u8 screenPosYBits;
    /* 0xD5 */ u8 screenPos;
    /* 0xD6 */ u16 miscSw;
    /* 0xD8 */ u8 cardSlots;
    /* 0xD9 */ u8 hopperCh;
    /* 0xDA */ u8 gpOut;
    /* 0xDB */ u8 analogOut;
    /* 0xDC */ u8 charOutWidth;
    /* 0xDD */ u8 charOutHeight;
    /* 0xDE */ u8 charOutType;
    /* 0xDF */ u8 hasBackup;
} JvsNode;

typedef struct JvsEvent {
    u8 node;
    u8 cmd;
    u8 err;
    u8 detail; /* err 0x20: the node's reply status byte; 0 otherwise */
} JvsEvent;

typedef struct JvsCmd {
    /* 0x0000 */ u8 buf[0x80];
    /* 0x0080 */ u16 len;
    /* 0x0084 */ s32 cur[16];
    /* 0x00C4 */ s32 next[16];
    /* 0x0104 */ u32 vendorCmdHandler; /* u8 (*)(node, cmdIndex): called for unknown reply commands; nonzero marks the node status 7 */
    /* 0x0108 */ u8 pendingAddress;
    /* 0x0109 */ u8 nodeCount;
    /* 0x010A */ u8 qrd;
    /* 0x010B */ u8 qwr;
    /* 0x010C */ JvsEvent queue[256];
    /* 0x050C */ JvsNode node[16];
    /* 0x130C */ JvsReq req[3][16]; /* cur[] and next[] pick the bank, 0 to 2 */
    /* 0x4FCC */ JvsReq* curReq;
    /* 0x4FD0 */ u8 pad4FD0[0x10];
} JvsCmd;

typedef struct JvsTx {
    /* 0x000 */ u8 buf[0x80];
    /* 0x080 */ u8 rx[0x80];
    /* 0x100 */ u32 err[4];
    /* 0x110 */ u16 len;
    /* 0x112 */ u8 pad112[2];
    /* 0x114 */ u8 result;
    /* 0x115 */ u8 replyE0; /* reply 0xE0 / 0xE1, 0x80 until one arrives */
    /* 0x116 */ u8 replyE1;
    /* 0x117 */ u8 siStatus[3];
    /* 0x11A */ u8 serial[0x10]; /* reply 0x11: baseboard serial */
    /* 0x12A */ u8 statusHi; /* reply 0x10 (BaseReq_GetStatus) */
    /* 0x12B */ u8 statusLo;
    /* 0x12C */ u16 analog[4];
    /* 0x134 */ u8 firmVerHi; /* reply 0x15 */
    /* 0x135 */ u8 firmVerLo;
    /* 0x136 */ u8 fpgaVerHi; /* reply 0x16 */
    /* 0x137 */ u8 fpgaVerLo;
    /* 0x138 */ u32 boardInfoCode; /* reply 0x1F, before boardInfo */
    /* 0x13C */ u8 boardInfo[0x10]; /* reply 0x1F: [0] commVer, [2..3] boardId (see AmSys init) */
    /* 0x14C */ u16 packetCount;
    /* 0x150 */ u8* packet[64];
    /* 0x250 */ JvsRing ring[2];
} JvsTx;

extern JvsCmd g_jvsCmd;
extern JvsTx g_jvsTx;

#endif
