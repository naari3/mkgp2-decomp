#include <triforce/amsrv_private.h>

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

s32 fn_80291134(u8 ch) {
    NetPacket* req = NetChan_RxPacketByIndex(ch);
    NetPacket* rsp = NetChan_TxPacketByIndex(ch);
    u32* base = Net_GetResetState();
    u32* p;
    int i;

    StoreSwappedWord(p = PacketWordAddress(req, base[1]), req->arg[0]);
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
