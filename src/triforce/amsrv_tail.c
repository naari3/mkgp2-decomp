#include <triforce/amsrv_private.h>

s32 AmSrv_ReadStateWord(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();

    u32 idx = BSWAP32(req->result);

    rsp->result = BSWAP32(base[0]);
    rsp->arg[0] = BSWAP32(base[idx + 2]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

s32 fn_802913CC(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();

    base[7] = BSWAP32(req->result);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

s32 AmSrv_WriteMem32(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();
    u32 addr = base[1] + BSWAP32(req->result);

    if (addr & 3) {
        rsp->result = 0;
    } else {
        *(u32*)addr = BSWAP32(req->arg[0]);
        rsp->result = BSWAP32(base[0]);
    }
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

s32 AmSrv_ReadMem32(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();
    u32 addr = base[1] + BSWAP32(req->result);

    if (addr & 3) {
        rsp->result = 0;
        rsp->arg[0] = 0;
    } else {
        rsp->result = BSWAP32(base[0]);
        rsp->arg[0] = BSWAP32(*(u32*)addr);
    }
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

s32 AmSrv_SetMemBase(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();

    base[1] = BSWAP32(req->result);
    rsp->result = BSWAP32(base[0]);
    REPLY(rsp, req);
    NetChan_Reply(ch);
    return 1;
}

s32 fn_80291690(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();

    *(u16*)((u8*)base + 0x18) = BSWAP16(req->flags);
    return 1;
}

s32 fn_802916E4(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();

    *(u16*)((u8*)base + 0x18) = BSWAP16(req->flags);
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
