#ifndef TRIFORCE_AMSRV_PRIVATE_H
#define TRIFORCE_AMSRV_PRIVATE_H
/* Triforce media board service: board-side requests that read and write
 * game memory, plus the two link status blocks. */
#include <dolphin.h>
#include <string.h>

#include "triforce/net_packet.h"
#include "triforce/net_reset_state.h"

typedef struct NetLinkA {
    /* 0x00 */ u32 cfg[6];
    /* 0x18 */ s32 alignTx; /* set to 1 like AcState.alignTx */
    /* 0x1C */ s32 alignRx;
    /* 0x20 */ OSSemaphore sem;
    /* 0x2C */ s32 ready;
    /* 0x30 */ u8 id; /* request channel, as AcSock.id */
    /* 0x31 */ u8 busy;
    /* 0x34 */ s32 result;
    /* 0x38 */ u32 cfg0;
    /* 0x3C */ u8 pad3C[4];
} NetLinkA;

typedef struct NetLinkB {
    /* 0x00 */ u32 cfg0;
    /* 0x04 */ u32 cfg1;
    /* 0x08 */ u32 pad08;
    /* 0x0C */ u32 cfg2;
    /* 0x10 */ u32 cfg3;
    /* 0x14 */ OSSemaphore sem;
    /* 0x20 */ s32 ready;
    /* 0x24 */ u32 pad24[2];
    /* 0x2C */ u32 cfg0b;
    /* 0x30 */ u8 pad30[0x10];
} NetLinkB;

extern NetPacket* NetChan_TxPacketByIndex(u8 ch);
extern NetPacket* NetChan_RxPacketByIndex(u8 ch);
extern s32 NetChan_Reply(u8 ch);
extern NetResetState* Net_GetResetState(void);
extern s32 NetSys_Request106(void);

#define BSWAP16(v) ((((v) << 8) & 0xFF00) | (((v) >> 8) & 0xFF))
/* The same form as amnet_priv.h (each byte masked before it is shifted). It
 * is more nodes per use than shift-then-mask, and that is visible: a
 * handler that swaps seven words in a row is long enough for the code
 * generator to start a new block before the reply header
 * (AmSrv_ReadMemBlock, AmSrv_WriteMemBlock). */
#define BSWAP32(v) ((((v) & 0xFFu) << 24) | (((v) & 0xFF00u) << 8) | (((v) & 0xFF0000u) >> 8) | ((v) >> 24))


#define REPLY(rsp, req)                                     \
    do {                                                    \
        (rsp)->id = (req)->id;                              \
        (rsp)->sub = (req)->sub;                            \
        (rsp)->flags = BSWAP16(BSWAP16((req)->flags) | 0x8000); \
    } while (0)

#endif
