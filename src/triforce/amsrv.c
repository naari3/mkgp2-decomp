/* Triforce media board service: board-side requests that read and write
 * game memory, plus the two link status blocks. */
#include <stddef.h>
#include <triforce/amsrv_private.h>

static NetLinkA LinkA __attribute__((aligned(32)));
static NetLinkB LinkB;

/* Sends the network board command 0x106 (no arguments; the boot code sends
 * it right after closing every socket) and waits for its reply. -2 while
 * another request is in flight, otherwise the reply. */
s32 AmSrv_LinkARequest106(void) {
    NetLinkA* l = &LinkA;
    OSSemaphore* sem;

    if (l->ready == 0) {
        return -2;
    }
    sem = &l->sem;
    OSWaitSemaphore(sem);
    l->ready = 0;
    l->id = 0;
    l->result = 0;
    OSSignalSemaphore(sem);
    l->busy = 1;
    l->result = NetSys_Request106();
    OSWaitSemaphore(sem);
    l->ready = 1;
    OSSignalSemaphore(sem);
    return l->result;
}

/* Sets up the request block with the board's 6 config words. */
s32 AmSrv_InitLinkA(u32* cfg) {
    memset(&LinkA, 0, offsetof(NetLinkA, pad3C));
    OSInitSemaphore(&LinkA.sem, 1);
    LinkA.cfg[0] = cfg[0];
    LinkA.cfg[1] = cfg[1];
    LinkA.cfg[2] = cfg[2];
    LinkA.cfg[3] = cfg[3];
    LinkA.cfg[4] = cfg[4];
    LinkA.cfg[5] = cfg[5];
    LinkA.alignTx = 1;
    LinkA.alignRx = 1;
    LinkA.ready = 1;
    LinkA.cfg0 = cfg[0];
    return 0;
}

/* Sets up the second block with the board's 4 config words. */
s32 AmSrv_InitLinkB(u32* cfg) {
    memset(&LinkB, 0, offsetof(NetLinkB, pad30));
    OSInitSemaphore(&LinkB.sem, 1);
    LinkB.cfg0 = cfg[0];
    LinkB.cfg1 = cfg[1];
    LinkB.cfg2 = cfg[2];
    LinkB.cfg3 = cfg[3];
    LinkB.ready = 1;
    LinkB.cfg0b = cfg[0];
    return 0;
}

/* The handlers below answer requests from the media board (kAmSrvDispatch):
 * each reads the request on ch and replies on it. This one stores two words
 * of the shared state (nothing in the game reads them). */
s32 AmSrv_SetStateWords9And10(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->word24 = BSWAP32(req->result);
    rs->word28 = BSWAP32(req->arg[0]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Writes 6 words at memBase + offset (rounded down to a word). */
s32 AmSrv_WriteMemBlock(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();
    u32 addr = rs->memBase + BSWAP32(req->result);
    u32* p = (u32*)(addr & ~3);

    p[0] = BSWAP32(req->arg[0]);
    p[1] = BSWAP32(req->arg[1]);
    p[2] = BSWAP32(req->arg[2]);
    p[3] = BSWAP32(req->arg[3]);
    p[4] = BSWAP32(req->arg[4]);
    p[5] = BSWAP32(req->arg[5]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Replies with the 7 words at memBase + offset. */
s32 AmSrv_ReadMemBlock(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();
    u32 addr = rs->memBase + BSWAP32(req->result);
    u32* p = (u32*)(addr & ~3);

    rsp->result = BSWAP32(p[0]);
    rsp->arg[0] = BSWAP32(p[1]);
    rsp->arg[1] = BSWAP32(p[2]);
    rsp->arg[2] = BSWAP32(p[3]);
    rsp->arg[3] = BSWAP32(p[4]);
    rsp->arg[4] = BSWAP32(p[5]);
    rsp->arg[5] = BSWAP32(p[6]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Replies with the address of shared block idx (Net_SetSharedBlock), which
 * the board can then read with the memory commands. idx is not checked. */
s32 AmSrv_ReadStateWord(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    u32 idx = BSWAP32(req->result);

    rsp->result = BSWAP32(rs->status);
    rsp->arg[0] = BSWAP32(((u32*)rs->shared)[idx]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* The error code acLibUpdateMedia reports with a reset request. */
s32 AmSrv_SetResetError(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->error = BSWAP32(req->result);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Writes one word at memBase + offset; refused (0) when not word-aligned. */
s32 AmSrv_WriteMem32(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();
    u32 addr = rs->memBase + BSWAP32(req->result);

    if (addr & 3) {
        rsp->result = 0;
    } else {
        *(u32*)addr = BSWAP32(req->arg[0]);
        rsp->result = BSWAP32(rs->status);
    }
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Replies with the word at memBase + offset; 0 when not word-aligned. */
s32 AmSrv_ReadMem32(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();
    u32 addr = rs->memBase + BSWAP32(req->result);

    if (addr & 3) {
        rsp->result = 0;
        rsp->arg[0] = 0;
    } else {
        rsp->result = BSWAP32(rs->status);
        rsp->arg[0] = BSWAP32(*(u32*)addr);
    }
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Sets the base address of the memory commands. */
s32 AmSrv_SetMemBase(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->memBase = BSWAP32(req->result);
    rsp->result = BSWAP32(rs->status);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

/* Commands 3 and 2: the board asks for a reset (the kind is in the request's
 * flags; acLibUpdateMedia acts on it). No reply. */
s32 AmSrv_SetResetKind_Cmd3(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->kind = BSWAP16(req->flags);
    return 1;
}

s32 AmSrv_SetResetKind_Cmd2(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->kind = BSWAP16(req->flags);
    return 1;
}

/* Replies with only the "done" flag (0x80): the commands nothing here
 * handles. */
s32 AmSrv_Ack(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);

    rsp->id = req->id;
    rsp->sub = req->sub;
    rsp->flags = 0x80;
    NetChan_Reply(ch);
    return 1;
}

