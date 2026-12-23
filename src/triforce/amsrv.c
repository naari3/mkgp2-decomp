#include <triforce/amsrv_private.h>

static NetLinkA LinkA;
static NetLinkB LinkB;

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

s32 AmSrv_InitLinkA(u32* cfg) {
    memset(&LinkA, 0, 0x3C);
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

s32 AmSrv_InitLinkB(u32* cfg) {
    memset(&LinkB, 0, 0x30);
    OSInitSemaphore(&LinkB.sem, 1);
    LinkB.cfg0 = cfg[0];
    LinkB.cfg1 = cfg[1];
    LinkB.cfg2 = cfg[2];
    LinkB.cfg3 = cfg[3];
    LinkB.ready = 1;
    LinkB.cfg0b = cfg[0];
    return 0;
}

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

/* fakematch (compiler setting): match the common-subexpression setting of the
 * paired read handler. natural: apply the setting to both in their original TU. */
#pragma push
#pragma opt_common_subs off
static inline u32* PacketWordAddress(const NetPacket* req, u32 base) {
    return (u32*)((base + BSWAP32(req->result)) & ~3U);
}

static inline void StoreSwappedWord(u32* dest, u32 value) {
    *dest = BSWAP32(value);
}

s32 AmSrv_WriteMemBlock(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();
    u32* p;
    int i;

    StoreSwappedWord(p = PacketWordAddress(req, rs->memBase), req->arg[0]);
    for (i = 1; i < 6; ++i) {
        p[i] = BSWAP32(req->arg[i]);
    }
    {
        u32 fl;
        rsp->id = req->id;
        rsp->sub = req->sub;
        fl = BSWAP16(req->flags) | 0x8000;
        rsp->flags = BSWAP16(fl);
    }
    NetChan_Reply(ch);
    return 1;
}

#pragma pop

/* fakematch (pragma): opt_common_subs off for this function (reset after it); as
 * a file setting it breaks the unit (tried 12-23). natural: no pragma. */
#pragma opt_common_subs off
/* Matches with opt_common_subs off; the reply header is spelled out so the
 * flag word still goes through one byte-reversed store. */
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
    {
        u32 fl;
        rsp->id = req->id;
        rsp->sub = req->sub;
        fl = BSWAP16(req->flags) | 0x8000;
        rsp->flags = BSWAP16(fl);
    }
    NetChan_Reply(ch);
    return 1;
}
#pragma opt_common_subs reset

s32 AmSrv_ReadStateWord(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    u32 idx = BSWAP32(req->result);

    rsp->result = BSWAP32(rs->status);
    rsp->arg[0] = BSWAP32(((u32*)rs->cb)[idx]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

s32 AmSrv_SetStateWord7(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->error = BSWAP32(req->result);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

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

s32 AmSrv_SetStateFlags_Cmd3(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->kind = BSWAP16(req->flags);
    return 1;
}

s32 AmSrv_SetStateFlags_Cmd2(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    NetResetState* rs = Net_GetResetState();

    rs->kind = BSWAP16(req->flags);
    return 1;
}

s32 AmSrv_Ack(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);

    rsp->id = req->id;
    rsp->sub = req->sub;
    rsp->flags = 0x80;
    NetChan_Reply(ch);
    return 1;
}

