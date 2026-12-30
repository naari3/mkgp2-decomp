#include <triforce/amnet_priv.h>
#include "triforce/amnet.h"

/* Sends channel ch's packet to its board (AmSys_SendThread). */
s32 Net_SendChannel(u8 ch) {
    OSSemaphore* sem = &g_amNet.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = Net_SendChannelImpl(ch);
    OSSignalSemaphore(sem);
    return ret;
}

NetTrace g_amNetTrace[8];
u32 g_amNetLog[0x1000];
NetChan g_amNetChans[64];
NetState g_amNet;

/* Five board-config tables; separate objects so Net_SetupDevice addresses them off
 * one pooled .rodata base (addi rX, base, 0x0/0x28/0x40/0x50/0x78). */
const u32 kNetSockCfgKind1[10] = {0x00800000, 0x00001000, 0x00000020, 0x00000000, 0x00000200, 0x00000200, 0x00A00000, 0x00100000, 0x00B00000, 0x00100000};
const u32 kNetLinkACfgKind1[6] = {0x00D00000, 0x00100000, 0x000FF000, 0x00000000, 0x00D00000, 0x00100000};
const u32 kNetLinkBCfgKind1[4] = {0x00C00000, 0x00001000, 0x00000020, 0x00000000};
const u32 kNetSockCfgKind3[10] = {0x00040000, 0x00001000, 0x00000020, 0x00000000, 0x00000200, 0x00000200, 0x00100000, 0x00080000, 0x00180000, 0x00080000};
const u32 kNetLinkACfgKind3[6] = {0x00080000, 0x00080000, 0x0007F000, 0x00000000, 0x00080000, 0x00080000};

const NetHandler kAmSrvHandlers0000[12] = {
    AmSrv_Ack, AmSrv_Ack, AmSrv_SetResetKind_Cmd2, AmSrv_SetResetKind_Cmd3, AmSrv_SetMemBase, AmSrv_ReadMem32,
    AmSrv_WriteMem32, AmSrv_SetResetError, AmSrv_ReadStateWord, AmSrv_Ack, AmSrv_ReadMemBlock, AmSrv_WriteMemBlock,
};

const NetHandler kAmSrvHandlers0300[4] = {AmSrv_Ack, AmSrv_Ack, AmSrv_SetStateWords9And10, AmSrv_Ack};

const NetDispatch kAmSrvDispatch[3] = {
    {0x0000, 12, kAmSrvHandlers0000},
    {0x0300, 4, kAmSrvHandlers0300},
    {0, 0, NULL},
};

const u8 kAmMediaBoardIds[] = {0x21, 0x29, 0};

/* Debug helper stripped from the final link; fixes the order of the statics. */
void NetResetTrace(void) {
    g_amNetTrace[0].flags = 0;
    g_amNetLog[0] = 0;
    g_amNetChans[0].dev = 0;
    g_amNet.numDev = 0;
}

u32 g_amNetTraceSeq;
u32 g_amNetLogPos;

/* Net_HandleIrqImpl calls g_amNetIrqHandlers[kind] with the kind it decoded
 * from the IRQ status bits (and Net_Init calls entry 4 once); Net_SendChannelImpl
 * calls g_amNetAfterSendHandlers[dev->kind] after it has written the packet. */
void (*g_amNetIrqHandlers[5])(void) = {NULL, Net_AckIrqKind1, Net_AckIrqKind2, Net_AckIrqKind3, Net_AckIrqKind4};
void (*g_amNetAfterSendHandlers[5])(void) = {NULL, Net_AfterSendKind1, Net_AfterSendKind2, Net_AfterSendKind3, NULL};

/* Writes a 32-byte packet to the board's status mailbox (traced for the
 * network board 0xA9 when g_amNetTrace[0].flags asks). */
static inline void SendPacket(void* buf, NetDev* dev) {
    u32 addr = dev->statAddr;
    u8 id = dev->id;
    if ((g_amNetTrace[0].flags & 1) && id == AMNET_ID_NETWORK) TraceAdd('W', 'R', buf, addr, 0x20);
    DevWrite(buf, addr, 0x20);
    if ((g_amNetTrace[0].flags & 4) && id == AMNET_ID_NETWORK) {
        DCInvalidateRange(buf, 0x20);
        TraceAdd('W', '2', buf, -1, -1);
    }
}

/* Clears the board's command mailbox once its packet has been read. */
static inline void ClearPacket(NetDev* dev) {
    u8 raw[0x40];
    void* buf = ALIGN32(raw);
    u32 addr = dev->cmdAddr;
    u8 id = dev->id;
    memset(buf, 0, 0x20);
    if ((g_amNetTrace[0].flags & 2) && id == AMNET_ID_NETWORK) TraceAdd('C', 'L', buf, addr, 0x20);
    DevSend(buf, addr, id);
}

static inline NetChan* ChannelFor(u32 index) {
    NetChan* c = g_amNetChans;
    c += index;
    return c;
}

static inline u8 ChannelDeviceId(u32 ch) {
    if (ch <= 0x3F) return g_amNetChans[ch].dev;
    return 0;
}

static inline NetDev* ChannelDevice(u32 ch, u8* devId) {
    *devId = ChannelDeviceId(ch);
    return FindDev(*devId);
}

static inline NetPacket* AlignPacket(u8* raw) {
    return ALIGN32(raw);
}
/* Waits for the board to take the last packet, writes this channel's, and
 * pokes the board by its kind. A packet with the reply flag (0x80) ends the
 * exchange: the channel is freed. 3 for no channel (0xFF). */
s32 Net_SendChannelImpl(u8 channel) {
    u8 devId;
    NetDev* dev;
    u32 addr;
    NetPacket* pkt;
    u8 raw[0x40];
    OSSemaphore* sem;

    LOG((channel << 16) | 0x20000000 | (u16)g_amNet.txCount);
    if (channel == 0xFF) {
        return 3;
    }
    devId = ChannelDeviceId(channel);
    dev = FindDev(devId);
    DevWaitIdle(dev->statAddr, AlignPacket(raw));
    pkt = TxPacket((u32)channel);
    if ((g_amNetTrace[0].flags & 2) && devId == AMNET_ID_NETWORK) {
        TraceAdd('T', 'R', pkt, dev->statAddr, 0x20);
    }
    SendPacket(pkt, dev);
    {
        u32 kind = dev->kind;
        if (kind <= 3 && g_amNetAfterSendHandlers[kind] != NULL) {
            g_amNetAfterSendHandlers[kind]();
        }
    }
    g_amNet.txCount++;
    LOG((pkt->id << 16) | 0x30000000 | BSWAP16(pkt->flags));
    if (pkt->flags & 0x80) {
        sem = &g_amNet.sem;
        OSSignalSemaphore(sem);
        if ((u32)channel <= 0x3F) {
            OSWaitSemaphore(sem);
            FreeChan(ChannelFor(channel));
            OSSignalSemaphore(sem);
        }
        OSWaitSemaphore(sem);
    }
    return 0;
}

/* Handles a board interrupt of the given kind (AmSys_IrqThread). */
s32 Net_HandleIrq(u8 kind) {
    OSSemaphore* sem = &g_amNet.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = Net_HandleIrqImpl(kind);
    OSSignalSemaphore(sem);
    return ret;
}

static inline NetHandler HandlerFor(NetPacket* pkt);

/* Puts a request from the board in a free channel and runs its AmSrv
 * handler. 0xFF when all 64 channels are in use. */
static inline u8 OpenChan(NetPacket* pkt, u8 dev) {
    u8 ch = NetChan_PostIncoming(pkt);
    if (ch == 0xFF) {
        return 0xFF;
    }
    if (ch <= 0x3F) {
        g_amNetChans[ch].dev = dev;
    }
    HandlerFor(pkt)(ch);
    return ch;
}

/* The AmSrv handler for a request: the command's high byte picks the table
 * of kAmSrvDispatch, its low byte the entry. AmSrv_Ack for anything else. */
static inline NetHandler HandlerFor(NetPacket* pkt) {
    s32 idx;
    u16 cmd;
    const NetDispatch* d;
    const NetHandler* fns;
    cmd = BSWAP16(pkt->flags);
    d = kAmSrvDispatch;
    while ((fns = d->fns) != NULL) {
        if ((cmd & 0x7F00) == d->key) {
            idx = cmd & 0xFF;
            if (idx < d->count) return fns[idx];
            break;
        }
        d++;
    }
    return AmSrv_Ack;
}

/* Reads the packet the board of this kind left in its command mailbox: a
 * reply goes to the channel waiting for it, a request is handled. The first
 * packet must be the board's hello (0x180). 4 no such board or no hello yet,
 * 3 empty, 2 no free channel. */
s32 Net_HandleIrqImpl(u8 kind) {
    u8 devId;
    NetDev* dev;
    OSSemaphore* sem;
    NetPacket* pkt;
    NetPacket* rx;
    u8 ch;
    s32 ret;
    u8 raw[0x40];
    void* buf;

    buf = ALIGN32(raw);
    ret = 0;
    LOG((u16)g_amNet.rxCount | 0x21000000);
    if (!Net_FindDeviceOfKind(0, kind, &devId)) {
        return 4;
    }
    dev = FindDev(devId);
    DevReadPkt(dev->cmdAddr, buf);
    pkt = buf;
    if (pkt->flags == 0) {
        ret = 3;
    } else {
        if (!(dev->flags & NET_DEV_GREETED)) {
            if (pkt->flags != 0x180) {
                ret = 4;
            } else {
                dev->flags |= NET_DEV_GREETED;
            }
        }
        if (dev->flags & NET_DEV_GREETED) {
            LOG((pkt->id << 16) | 0x31000000 | BSWAP16(pkt->flags));
            if (pkt->flags & 0x80) {
                rx = FindRx(pkt->id);
                if (rx != NULL) {
                    memcpy(rx, pkt, 0x20);
                }
            } else {
                sem = &g_amNet.sem;
                OSSignalSemaphore(sem);
                ch = OpenChan(pkt, devId);
                OSWaitSemaphore(sem);
                if (ch == 0xFF) {
                    ret = 2;
                }
            }
        }
    }
    ClearPacket(dev);
    return ret;
}

/* Waits for a board interrupt (Net_OnExiIrq) and returns its kind in out:
 * 3 network board, 2 media board 0x29, 1 media board 0x21, by the status
 * bits 0x10, 4 and 2. The interrupt is acknowledged first. */
s32 Net_WaitIrq(u8* out) {
    u16 status;
    u32 index;
    u8 kind;

    do {
        OSWaitSemaphore(&g_amNet.irqSem);
        kind = 0;
        AmExi_ReadIrqStatus(0, 2, &status);
        if (status & 0x10) {
            kind = 3;
        } else if (status & 4) {
            kind = 2;
        } else if (status & 2) {
            kind = 1;
        }
        if (kind == 0) {
            g_amNet.rxCount++;
        }
    } while (kind == 0);
    OSSignalSemaphore(&g_amNet.irqSem);
    index = kind;
    if (index <= 4 && g_amNetIrqHandlers[index] != NULL) {
        g_amNetIrqHandlers[index]();
    }
    *out = kind;
    g_amNet.rxCount++;
    LOG(0x11000000);
    return 1;
}

/* EXI interrupt: wakes Net_WaitIrq. */
void Net_OnExiIrq(void) {
    OSSignalSemaphore(&g_amNet.irqSem);
}

/* The channel functions below take a request id, except the ByIndex ones,
 * which take the slot number the AmSrv handlers get. Whether the reply to
 * request id has come. */
BOOL NetChan_HasReply(u8 id) {
    NetChan* c = FindChan(id);
    if (c != NULL) {
        return c->rx.flags != 0;
    }
    return FALSE;
}

/* Which board request id goes to. */
s32 NetChan_SetDevice(u8 id, u8 dev) {
    NetChan* c = FindChan(id);
    if (c == NULL) {
        return 1;
    }
    c->dev = dev;
    return 0;
}

NetPacket* NetChan_TxPacketByIndex(u8 ch) {
    return TxPacket(ch);
}

NetPacket* NetChan_GetTx(u8 id) {
    NetChan* c = FindChan(id);
    if (c != NULL) {
        return &c->tx;
    }
    return NULL;
}

NetPacket* NetChan_RxPacketByIndex(u8 ch) {
    return RxPacket(ch);
}

NetPacket* NetChan_GetRx(u8 id) {
    return FindRx(id);
}

/* Clears request id's channel. */
s32 NetChan_Free(u8 id) {
    OSSemaphore* sem = &g_amNet.sem;
    s32 ret = 1;
    NetChan* c;

    OSWaitSemaphore(sem);
    c = FindChan(id);
    if (c != NULL) {
        LOG((c - g_amNetChans) | 0xC0000000);
        memset(c, 0, sizeof(NetChan));
        ret = 0;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Puts a packet from the board in a free channel; its slot, or 0xFF. */
u8 NetChan_PostIncoming(NetPacket* pkt) {
    NetChan* c;
    OSSemaphore* sem = &g_amNet.sem;
    u8 ret = 0xFF;
    s32 i;

    OSWaitSemaphore(sem);
    for (i = 0, c = g_amNetChans; i < 64; c++, i++) {
        if (c->rx.flags == 0 && c->tx.flags == 0) {
            memcpy(&c->rx, pkt, 0x20);
            LOG((c - g_amNetChans) | 0xA1000000);
            ret = i;
            break;
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

static inline NetChan* FindChanFrom(NetChan* c, u8 id) {
    s32 i;
    for (i = 0; i < 64; c++, i++) {
        if (!(c->tx.flags & 0x80) && c->tx.id == id) return c;
    }
    return NULL;
}

/* The next request id after the last one that no open request uses (never 0). */
static inline u8 NextChannelId(NetState* state, NetChan* channels) {
    u8 id = state->lastId;
    do {
        id++;
        if (id == 0) id++;
    } while (FindChanFrom(channels, id) != NULL);
    return id;
}

/* Opens a channel for a new request: its id, or 0 when all 64 are in use. */
u8 NetChan_Alloc(void) {
    OSSemaphore* sem = &g_amNet.sem;
    u8 ret = 0;
    NetChan* c;
    NetState* state;
    NetChan* channels;
    s32 n;
    u8 id;

    OSWaitSemaphore(sem);
    channels = g_amNetChans;
    c = channels;
    for (n = 64; n != 0; n--) {
        if (c->rx.flags == 0 && c->tx.flags == 0) {
            state = &g_amNet;
            id = NextChannelId(state, channels);
            c->tx.id = id;
            c->tx.sub = 0;
            ret = id;
            state->lastId = id;
            c->tx.flags = 0xFF00;
            LOG((c - g_amNetChans) | 0xA0000000);
            break;
        }
        c++;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Sends slot ch's packet, through the send thread once AmSys has hooked it. */
s32 NetChan_Reply(u8 ch) {
    s32 ret = 0;
    if (g_amNet.sendHook != NULL) {
        g_amNet.sendHook(ch);
    } else {
        ret = LockedSend(ch);
    }
    return ret;
}

/* Sends request id's packet. 1 for an unknown id. */
s32 NetChan_Send(u8 id) {
    NetChan* c;
    s32 i;
    s32 n;

    if (id == 0) {
        return 1;
    }
    c = g_amNetChans;
    i = 0;
    for (n = 64; n != 0; n--) {
        if (!(c->tx.flags & 0x80) && c->tx.id == id) {
            return SendChan(i);
        }
        c++;
        i++;
    }
    return 1;
}

void Net_DevWrite(void* buf, u32 addr, u32 len) {
    DevWrite(buf, addr, len);
}

void Net_DevRead(u32 addr, void* buf, u32 len) {
    DevRead(addr, buf, len);
}

/* How many polls a request waits for its reply. */
u32 Net_GetTimeout(void) {
    return g_amNet.timeout;
}

NetResetState* Net_GetResetState(void) {
    return &g_amNet.rs;
}

/* One of the 4 block addresses the board can ask for with
 * AmSrv_ReadStateWord. */
s32 Net_SetSharedBlock(u32 idx, void* block) {
    if (idx > 3) {
        return 1;
    }
    g_amNet.rs.shared[idx] = block;
    return 0;
}

NetSendHook Net_SetSendHook(NetSendHook hook) {
    NetSendHook old = g_amNet.sendHook;
    g_amNet.sendHook = hook;
    return old;
}

void* Net_SetIrqHook(void* hook) {
    void* old = g_amNet.irqHook;
    g_amNet.irqHook = hook;
    return old;
}

/* Base address 0 (media board) or 1 (network board). */
s32 Net_SetBase(s32 idx, u32 base) {
    if (idx < 0 || idx > 1) {
        return 1;
    }
    g_amNet.base[idx] = base;
    return 0;
}

/* Wanted flag bits: bit 0 always, the sign bit selects reverse search. */
#define NET_WANT(m) (((m) | 1) & 0x7FFFFFFF)

/* The first board (the last with NET_FIND_REVERSE) of this kind that has all
 * the flag bits of mask. FALSE if none. */
s32 Net_FindDeviceOfKind(s32 mask, u8 kind, u8* out) {
    s32 rev = mask & NET_FIND_REVERSE;
    NetDev* dev;
    u32 i;

    for (i = 0; i < g_amNet.numDev; i++) {
        if (rev) {
            dev = &g_amNet.dev[g_amNet.numDev - 1 - i];
        } else {
            dev = &g_amNet.dev[i];
        }
        if (dev->kind == kind && NET_WANT(mask) == (NET_WANT(mask) & dev->flags)) {
            if (out != NULL) {
                *out = dev->id;
            }
            return 1;
        }
    }
    return 0;
}

/* As Net_FindDeviceOfKind, of any kind. */
s32 Net_FindDevice(s32 mask, u8* out) {
    u32 want = (mask | 1) & 0x7FFFFFFF;
    s32 rev = mask & NET_FIND_REVERSE;
    NetDev* dev;
    u32 i;

    for (i = 0; i < g_amNet.numDev; i++) {
        if (rev) {
            dev = &g_amNet.dev[g_amNet.numDev - 1 - i];
        } else {
            dev = &g_amNet.dev[i];
        }
        if (want == (want & dev->flags)) {
            if (out != NULL) {
                *out = dev->id;
            }
            return 1;
        }
    }
    return 0;
}

/* 8, or the low 3 bits of media board 0x29's hardware flags. */
u32 Net_GetCoinSlotCount(void) {
    u32 ret = 8;
    if (g_amNet.numDev != 0 && FindDev(0x29) != NULL) {
        ret = (u8)(g_amNet.hwFlags & 7);
    }
    return ret;
}

/* Clears the 32-byte mailbox at addr by a plain write (traced as clear and
 * write for the network board); ResetDevAddress does the same with the
 * address read through a pointer. */
static inline void ResetDevClear(u32 addr, NetDev* dev) {
    u8 raw[0x40];
    u8 id;
    void* buf;
    buf = ALIGN32(raw);
    id = dev->id;
    memset(buf, 0, 0x20);
    if ((g_amNetTrace[0].flags & 2) && id == AMNET_ID_NETWORK) {
        TraceAdd('C', 'L', buf, addr, 0x20);
    }
    if ((g_amNetTrace[0].flags & 1) && id == AMNET_ID_NETWORK) {
        TraceAdd('W', 'R', buf, addr, 0x20);
    }
    DevWrite(buf, addr, 0x20);
    if ((g_amNetTrace[0].flags & 4) && id == AMNET_ID_NETWORK) {
        DCInvalidateRange(buf, 0x20);
        TraceAdd('W', '2', buf, -1, -1);
    }
}

/* Device memory through a 32-byte aligned buffer on the stack. Callers go
 * through the one-line wrappers below: without that second inline level
 * the buffers land elsewhere in the callers' frames (tried 12-28). */
static inline void ReadDeviceInfoImpl(u32 addr, void* info) {
    u8 raw[0x40];
    void* buf = ALIGN32(raw);
    DevRead(addr, buf, 0x20);
    memcpy(info, buf, 0x20);
}

static inline void WriteDeviceCommandImpl(u32 addr, void* cmd) {
    u8 raw[0x40];
    void* buf = ALIGN32(raw);
    memcpy(buf, cmd, 0x20);
    DevWrite(buf, addr, 0x20);
}

static inline u16 ReadDeviceHalfImpl(u32 addr) {
    u8 raw[0x40];
    void* buf = ALIGN32(raw);
    u32 v;
    DevRead(addr, buf, 0x20);
    v = *(u16*)buf;
    return BSWAP16(v);
}

static inline u32 ReadDeviceWordImpl(u32 addr) {
    u8 raw[0x40];
    u32* buf = (u32*)ALIGN32(raw);
    u32 v;
    DevRead(addr, buf, 0x20);
    v = *buf;
    return BSWAP32(v);
}

static inline void ReadDeviceInfo(u32 addr, void* info) {
    ReadDeviceInfoImpl(addr, info);
}

static inline void WriteDeviceCommand(u32 addr, void* cmd) {
    WriteDeviceCommandImpl(addr, cmd);
}

static inline u16 ReadDeviceHalf(u32 addr) {
    return ReadDeviceHalfImpl(addr);
}

static inline u32 ReadDeviceWord(u32 addr) {
    return ReadDeviceWordImpl(addr);
}

static inline void WriteDeviceWord(u32 addr, u32 val) {
    DevPoke(addr, val);
}

/* Clears the mailbox at addr through DevSend (traced as a clear). */
static inline void InitializeDevClear(u32 addr, NetDev* dev) {
    u8 raw[0x40];
    u8 id;
    void* buf;
    buf = ALIGN32(raw);
    id = dev->id;
    memset(buf, 0, 0x20);
    if ((g_amNetTrace[0].flags & 2) && id == AMNET_ID_NETWORK) {
        TraceAdd('C', 'L', buf, addr, 0x20);
    }
    DevSend(buf, addr, id);
}

/* InitializeDevClear for the command mailbox, written out again: calling
 * InitializeDevClear(dev->cmdAddr, dev) changes the code (tried 12-28). */
static inline void InitializeDevCommand(NetDev* dev) {
    u8 raw[0x40];
    void* buf;
    u32 addr;
    u8 id;
    buf = ALIGN32(raw);
    addr = dev->cmdAddr;
    id = dev->id;
    memset(buf, 0, 0x20);
    if ((g_amNetTrace[0].flags & 2) && id == AMNET_ID_NETWORK) {
        TraceAdd('C', 'L', buf, addr, 0x20);
    }
    DevSend(buf, addr, id);
}

static inline NetDev* FindSetupDevice(u8 id) {
    NetDev* dev = FindDev(id);
    return dev;
}

/* Sets up board id once it has started: its mailboxes, kind and flags, and
 * for the boards with sockets the socket and link tables. Board 0x29 is
 * given its firmware (blob) first. 5 while the board is not ready yet. */
s32 Net_SetupDevice(u8 id, NetBlob* blob) {
    NetDev* dev;
    u32 base;
    u32 off;
    u32 v;

    dev = FindSetupDevice(id);
    if (dev == NULL) {
        return 1;
    }
    switch (id) {
    case 0x21: {
        /* The device header workspace is a complete 32-byte packet. */
        u16 hdr[16];
        u8 info[0x20];
        u16 cmd[16];
        ReadDeviceInfo(0x80000040, info);
        memcpy(hdr, info, 8);
        if (memcmp(&hdr[2], "GCAM", 4) != 0) {
            cmd[1] = 0;
            cmd[0] = 0x100;
            cmd[2] = 0;
            cmd[3] = 0;
            WriteDeviceCommand(0x80000040, cmd);
            return 5;
        }
        base = BSWAP16(hdr[1]);
        base <<= 16;
        base |= BSWAP16(hdr[0]);
        g_amNet.hwFlags = ReadDeviceHalf(0x80000000);
        if (g_amNet.hwFlags & 0x100) {
            g_amNet.prio = 0;
        } else {
            g_amNet.prio = 1;
        }
        g_amNet.base[0] = base;
        g_amNet.base[1] = 0;
        dev->kind = 1;
        if (base != 0) {
            off = base - 0x01000000;
            dev->flags |= NET_DEV_READY | 4 | NET_DEV_SOCKETS;
            dev->cmdAddr = off + 0x900000;
            dev->statAddr = off + 0x900020;
            InitializeDevCommand(dev);
            InitializeDevClear(dev->statAddr, dev);
            memcpy(g_amNet.cfgA, kNetSockCfgKind1, sizeof(g_amNet.cfgA));
            g_amNet.cfgA[0] += off;
            g_amNet.cfgA[6] += off;
            g_amNet.cfgA[8] += off;
            AcSock_Init(g_amNet.cfgA);
            memcpy(g_amNet.cfgB, kNetLinkACfgKind1, sizeof(g_amNet.cfgB));
            g_amNet.cfgB[0] += off;
            g_amNet.cfgB[4] += off;
            AmSrv_InitLinkA(g_amNet.cfgB);
            memcpy(g_amNet.cfgC, kNetLinkBCfgKind1, sizeof(g_amNet.cfgC));
            g_amNet.cfgC[0] += off;
            AmSrv_InitLinkB(g_amNet.cfgC);
        }
        return 0;
    }
    case 0x29: {
        v = ReadDeviceWord(0x80000140);
        if (!(v & 1)) {
            if (blob != NULL && blob->len != 0 && blob->data != NULL) {
                DevWrite(blob->data, 0x84800000, blob->len);
                WriteDeviceWord(0x80000140, 0x01000000);
            }
            return 5;
        }
        g_amNet.prio = 1;
        g_amNet.hwFlags = ReadDeviceWord(0x80000120);
        dev->kind = 2;
        dev->flags |= NET_DEV_READY;
        dev->cmdAddr = 0x84000000;
        dev->statAddr = 0x84000020;
        InitializeDevClear(dev->cmdAddr, dev);
        InitializeDevClear(dev->statAddr, dev);
        return 0;
    }
    case AMNET_ID_NETWORK: {
        v = ReadDeviceWord(0x80000160);
        if (v & 1) {
            return 5;
        }
        g_amNet.base[1] = 0x89000000;
        dev->kind = 3;
        dev->flags |= NET_DEV_READY | NET_DEV_SOCKETS;
        dev->cmdAddr = 0x89000000;
        dev->statAddr = 0x89000200;
        InitializeDevClear(dev->cmdAddr, dev);
        InitializeDevClear(dev->statAddr, dev);
        memcpy(g_amNet.cfgA, kNetSockCfgKind3, sizeof(g_amNet.cfgA));
        g_amNet.cfgA[0] += 0x89000000;
        g_amNet.cfgA[6] += 0x89000000;
        g_amNet.cfgA[8] += 0x89000000;
        AcSock_Init(g_amNet.cfgA);
        memcpy(g_amNet.cfgB, kNetLinkACfgKind3, sizeof(g_amNet.cfgB));
        g_amNet.cfgB[0] += 0x89000000;
        g_amNet.cfgB[4] += 0x89000000;
        AmSrv_InitLinkA(g_amNet.cfgB);
        return 0;
    }
    default:
        return 1;
    }
}

static inline void ResetDevAddress(u32* address, NetDev* dev) {
    u8 raw[0x40];
    void* buf;
    u32 addr;
    u8 id;
    buf = ALIGN32(raw);
    addr = *address;
    id = dev->id;
    memset(buf, 0, 0x20);
    if ((g_amNetTrace[0].flags & 2) && id == AMNET_ID_NETWORK) {
        TraceAdd('C', 'L', buf, addr, 0x20);
    }
    if ((g_amNetTrace[0].flags & 1) && id == AMNET_ID_NETWORK) {
        TraceAdd('W', 'R', buf, addr, 0x20);
    }
    DevWrite(buf, addr, 0x20);
    if ((g_amNetTrace[0].flags & 4) && id == AMNET_ID_NETWORK) {
        DCInvalidateRange(buf, 0x20);
        TraceAdd('W', '2', buf, -1, -1);
    }
}

/* Clears board id's mailboxes. */
s32 Net_ResetDevice(u8 id) {
    NetDev* dev = FindDev(id);

    if (dev == NULL) {
        return 1;
    }
    ResetDevAddress(&dev->cmdAddr, dev);
    ResetDevClear(dev->statAddr, dev);
    switch (dev->kind) {
    case 1:
        break;
    case 2:
        DevPoke(0x84000040, 0);
        break;
    case 3:
        break;
    }
    return 0;
}

/* After media board id: adds the network board (0xA9) behind a 0x29 board.
 * Its id, or 0 when there is none. */
u8 Net_AddDevice(u8 id) {
    switch (id) {
    default:
    case 0x21:
        return 0;
    case 0x29:
        if (FindDev(AMNET_ID_NETWORK) == NULL && g_amNet.numDev < 2) {
            g_amNet.dev[g_amNet.numDev++].id = AMNET_ID_NETWORK;
            return AMNET_ID_NETWORK;
        }
        return 0;
    }
}

/* Asks for the media board's id (DVD command 0x65) and adds it if it is a
 * known one (0x21, 0x29). 0 if none. */
u8 Net_DetectMediaBoard(void) {
    DVDCommandBlock block;
    const u8* p;
    u32 v;
    u8 id;

    memset(&block, 0, sizeof(block));
    v = DVDCmd65Sync(&block);
    id = BSWAP32(v);
    for (p = kAmMediaBoardIds; *p != 0;) {
        if (*p++ == id) {
            if (FindDev(id) == NULL && g_amNet.numDev < 2) {
                g_amNet.dev[g_amNet.numDev++].id = id;
                return id;
            }
            return 0;
        }
    }
    return 0;
}

/* Masks the board interrupts and releases the EXI access. */
s32 Net_Shutdown(void) {
    u16 v;

    AmExi_ReadIrqMask(0, 2, &v);
    v |= 0x37F;
    AmExi_WriteIrqMask(0, 2, v);
    if (!AmSys_ExiRelease(0)) {
        return 1;
    }
    memset(&g_amNet, 0, sizeof(NetState));
    return 0;
}

/* Clears the channels, takes the EXI access and enables the board
 * interrupts. param is echoed to the board as the status word. */
s32 Net_Init(u32 param) {
    u16 v;

    memset(&g_amNet, 0, sizeof(NetState));
    g_amNet.rs.status = param;
    g_amNet.timeout = 0x01000000;
    OSInitSemaphore(&g_amNet.sem, 1);
    memset(g_amNetChans, 0, sizeof(g_amNetChans));
    if (!AmSys_ExiAcquire(0, 2)) {
        return 1;
    }
    OSInitSemaphore(&g_amNet.irqSem, 0);
    if (g_amNetIrqHandlers[4] != NULL) {
        g_amNetIrqHandlers[4]();
    }
    AmExi_SetExiCallback(2, (EXICallback)Net_OnExiIrq);
    AmExi_ReadIrqMask(0, 2, &v);
    v &= ~0x7E;
    AmExi_WriteIrqMask(0, 2, v);
    return 0;
}

/* Per-kind acknowledgements of an interrupt (g_amNetIrqHandlers) and pokes
 * after a send (g_amNetAfterSendHandlers). Kind 4 runs once from Net_Init. */
void Net_AckIrqKind4(void) {
    AmExi_WriteControl(0, 2, 0x201);
    AmExi_AckIrq(0, 2, 0x14);
}

void Net_AfterSendKind3(void) {
    u8 info[0x20];
    u8 raw[0x40];
    void* buf = ALIGN32(raw);

    DevRead(0x88000000, buf, 0x20);
    memcpy(info, buf, 0x20);
}

void Net_AckIrqKind3(void) {
    AmExi_AckIrq(0, 2, 0x10);
}

void Net_AfterSendKind2(void) {
    DevPoke(0x84000040, 0x01000000);
}

void Net_AckIrqKind2(void) {
    AmExi_AckIrq(0, 2, 4);
}

void Net_AfterSendKind1(void) {
    AmExi_WriteControl(0, 2, 0);
}

void Net_AckIrqKind1(void) {
    AmExi_WriteControl(0, 2, 0x201);
}

