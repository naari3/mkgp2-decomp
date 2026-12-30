#ifndef AMNET_PRIV_H
#define AMNET_PRIV_H
/* Triforce baseboard network transport: packet channels exchanged with the
 * media board through DVD-mapped command/status registers. */
#include <dolphin.h>
#include <string.h>

/* The network board, which Net_AddDevice adds behind a 0x29 media board;
 * AmSys asks it for the cabinet's IP. The trace flags log only its traffic. */
#define AMNET_ID_NETWORK 0xA9

typedef struct NetTrace {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 seq;
    /* 0x02 */ u8 op;
    /* 0x03 */ u8 dir;
    /* 0x04 */ void* buf;
    /* 0x08 */ u32 addr;
    /* 0x0C */ u32 size;
    /* 0x10 */ u8 data[0x20];
} NetTrace;

#include "triforce/net_packet.h"
#include "triforce/net_reset_state.h"

typedef struct NetChan {
    /* 0x00 */ NetPacket rx;
    /* 0x20 */ NetPacket tx;
    /* 0x40 */ u8 dev;
    /* 0x41 */ u8 pad41[0x1F];
} NetChan;

typedef struct NetDev {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 kind; /* Net_SetupDevice: 1 board 0x21, 2 board 0x29, 3 the network board;
                           indexes g_amNetAfterSendHandlers */
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ u32 flags;
    /* 0x08 */ u32 cmdAddr;
    /* 0x0C */ u32 statAddr;
} NetDev;

typedef s32 (*NetSendHook)(u8 ch);

typedef struct NetState {
    /* 0x00 */ u32 numDev;
    /* 0x04 */ NetDev dev[2];
    /* 0x24 */ NetResetState rs;
    /* 0x50 */ u32 base[2];
    /* 0x58 */ u32 cfgA[10];
    /* 0x80 */ u32 cfgB[6];
    /* 0x98 */ u32 cfgC[4];
    /* 0xA8 */ u16 hwFlags;
    /* 0xAA */ u8 prio;
    /* 0xAB */ u8 lastId;
    /* 0xAC */ u32 rxCount;
    /* 0xB0 */ void* irqHook; /* Net_SetIrqHook; nothing calls it */
    /* 0xB4 */ u32 txCount;
    /* 0xB8 */ NetSendHook sendHook;
    /* 0xBC */ OSSemaphore sem;
    /* 0xC8 */ u32 timeout;
    /* 0xCC */ OSSemaphore irqSem;
} NetState;

typedef struct NetBlob {
    u32 len;
    void* data;
} NetBlob;

typedef void (*NetHandler)(u8 ch);

typedef struct NetDispatch {
    u16 key;
    u16 count;
    const NetHandler* fns;
} NetDispatch;

extern BOOL DVDCmd66AsyncPrio(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback,
                        s32 prio);
extern s32 DVDCmd65Sync(DVDCommandBlock* block);
extern s32 DVDCmd67Sync(DVDCommandBlock* block, u32 arg);
extern BOOL AmExi_ReadIrqStatus(s32 chan, u32 dev, u16* data);
extern BOOL AmExi_AckIrq(s32 chan, u32 dev, u16 data);
extern BOOL AmExi_WriteIrqMask(s32 chan, u32 dev, u16 data);
extern BOOL AmExi_ReadIrqMask(s32 chan, u32 dev, u16* data);
extern BOOL AmExi_WriteControl(s32 chan, u32 dev, u16 data);
extern void AmExi_SetExiCallback(s32 chan, EXICallback callback);
extern void AmSrv_InitLinkA(u32* cfg);
extern void AmSrv_InitLinkB(u32* cfg);
extern void AmSrv_SetStateWords9And10(u8 ch);
extern void AmSrv_WriteMemBlock(u8 ch);
extern void AmSrv_ReadMemBlock(u8 ch);
extern void AmSrv_ReadStateWord(u8 ch);
extern void AmSrv_SetResetError(u8 ch);
extern void AmSrv_WriteMem32(u8 ch);
extern void AmSrv_ReadMem32(u8 ch);
extern void AmSrv_SetMemBase(u8 ch);
extern void AmSrv_SetResetKind_Cmd3(u8 ch);
extern void AmSrv_SetResetKind_Cmd2(u8 ch);
extern void AmSrv_Ack(u8 ch);
extern void AcSock_Init(u32* cfg);
extern BOOL AmSys_ExiRelease(s32);
extern BOOL AmSys_ExiAcquire(s32, s32);

void Net_OnExiIrq(void);
void Net_AckIrqKind4(void);
void Net_AfterSendKind3(void);
void Net_AckIrqKind3(void);
void Net_AfterSendKind2(void);
void Net_AckIrqKind2(void);
void Net_AfterSendKind1(void);
void Net_AckIrqKind1(void);

extern NetTrace g_amNetTrace[8];
extern u32 g_amNetLog[0x1000];
extern NetChan g_amNetChans[64];
extern NetState g_amNet;
extern u32 g_amNetLogPos;
extern u32 g_amNetTraceSeq;
extern void (*g_amNetIrqHandlers[5])(void);
extern void (*g_amNetAfterSendHandlers[5])(void);
extern const u32 kNetSockCfgKind1[10];
extern const NetHandler kAmSrvHandlers0000[12];
extern const NetHandler kAmSrvHandlers0300[4];
extern const NetDispatch kAmSrvDispatch[3];
extern const u8 kAmMediaBoardIds[3];
extern const char lbl_806DC934[5];

#define LOG(v) (g_amNetLog[g_amNetLogPos++ & 0xFFF] = (v))
/* rounds an address up to 32 bytes */
#define ALIGN32(p) ((void*)(((u32)(p) + 0x1F) & ~0x1F))
#define BSWAP16(v) ((((v) & 0xFFu) << 8) | (((v) & 0xFF00u) >> 8))
#define BSWAP32(v) ((((v) & 0xFFu) << 24) | (((v) & 0xFF00u) << 8) | (((v) & 0xFF0000u) >> 8) | ((v) >> 24))

/* One entry of the transfer trace ring. The sequence number goes in through
 * the index and the rest through a pointer to the entry: with this one form
 * every expansion in amnet.c comes out (the packet paths, the device probe
 * and the device reset), where an all-index or an all-pointer body each
 * matches only some of them. */
static inline void TraceAdd(u8 op, u8 dir, void* buf, u32 addr, u32 size) {
    NetTrace* t;
    u32 i = g_amNetTraceSeq & 7;
    g_amNetTrace[i].seq = g_amNetTraceSeq++;
    t = &g_amNetTrace[i];
    t->op = op;
    t->dir = dir;
    t->buf = buf;
    t->addr = addr;
    t->size = size;
    memcpy(t->data, buf, 0x20);
}

static inline void DevWrite(void* buf, u32 addr, u32 len) {
    DVDCommandBlock block;
    if (addr < 0x80000000) {
        memset(&block, 0, sizeof(block));
        DVDCmd67Sync(&block, g_amNet.prio);
    }
    DCFlushRange(buf, len);
    memset(&block, 0, sizeof(block));
    DVDCmd66AsyncPrio(&block, buf, len, addr, NULL, 2);
    while (DVDGetCommandBlockStatus(&block) != 0) {
    }
}

static inline void DevRead(u32 addr, void* buf, u32 len) {
    DVDCommandBlock block;
    if (addr < 0x80000000) {
        memset(&block, 0, sizeof(block));
        DVDCmd67Sync(&block, g_amNet.prio);
    }
    DCInvalidateRange(buf, len);
    memset(&block, 0, sizeof(block));
    DVDReadAbsAsyncPrio(&block, buf, len, addr, NULL, 2);
    while (DVDGetCommandBlockStatus(&block) != 0) {
    }
}

static inline void DevReadPkt(u32 addr, void* buf) {
    DevRead(addr, buf, 0x20);
}

static inline void DevWaitIdle(u32 addr, NetPacket* stat) {
    do {
        DevReadPkt(addr, stat);
    } while (stat->flags != 0);
}

static inline void DevSend(void* buf, u32 addr, u8 id) {
    if ((g_amNetTrace[0].flags & 1) && id == AMNET_ID_NETWORK) {
        TraceAdd('W', 'R', buf, addr, 0x20);
    }
    DevWrite(buf, addr, 0x20);
    if ((g_amNetTrace[0].flags & 4) && id == AMNET_ID_NETWORK) {
        DCInvalidateRange(buf, 0x20);
        TraceAdd('W', '2', buf, -1, -1);
    }
}

static inline void DevPoke(u32 addr, u32 val) {
    u8 raw[0x40];
    void* buf = ALIGN32(raw);
    memset(buf, 0, 0x20);
    *(u32*)buf = val;
    DevWrite(buf, addr, 0x20);
}

static inline NetDev* FindDev(u8 id) {
    NetDev* dev = g_amNet.dev;
    u32 i;
    for (i = 0; i < g_amNet.numDev; i++, dev++) {
        if (id == dev->id) {
            return dev;
        }
    }
    return NULL;
}

static inline NetChan* FindChan(u8 id) {
    NetChan* c = g_amNetChans;
    s32 i;
    for (i = 0; i < 64; c++, i++) {
        if (!(c->tx.flags & 0x80) && c->tx.id == id) {
            return c;
        }
    }
    return NULL;
}

static inline NetPacket* FindRx(u8 id) {
    NetChan* c = FindChan(id);
    if (c != NULL) {
        return &c->rx;
    }
    return NULL;
}

static inline NetPacket* TxPacket(u8 ch) {
    if (ch <= 0x3F) {
        return &g_amNetChans[ch].tx;
    }
    return NULL;
}

static inline NetPacket* RxPacket(u8 ch) {
    if (ch <= 0x3F) {
        return &g_amNetChans[ch].rx;
    }
    return NULL;
}

static inline void FreeChan(NetChan* c) {
    LOG((c - g_amNetChans) | 0xC1000000);
    memset(c, 0, sizeof(NetChan));
}

static inline NetHandler GetHandler(u16 cmd) {
    const NetDispatch* d;
    for (d = kAmSrvDispatch; d->fns != NULL; d++) {
        if ((cmd & 0x7F00) == d->key) {
            u8 idx = cmd;
            if (idx < d->count) {
                return d->fns[idx];
            }
            break;
        }
    }
    return AmSrv_Ack;
}

s32 Net_SendChannelImpl(u8 ch);
s32 Net_HandleIrqImpl(u8 kind);
u8 NetChan_PostIncoming(NetPacket* pkt);
s32 Net_FindDeviceOfKind(s32 mask, u8 kind, u8* out);

static inline s32 LockedSend(u8 ch) {
    OSSemaphore* sem = &g_amNet.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = Net_SendChannelImpl(ch);
    OSSignalSemaphore(sem);
    return ret;
}

static inline s32 SendChan(u8 ch) {
    s32 ret = 0;
    if (g_amNet.sendHook != NULL) {
        g_amNet.sendHook(ch);
    } else {
        ret = LockedSend(ch);
    }
    return ret;
}


#endif
