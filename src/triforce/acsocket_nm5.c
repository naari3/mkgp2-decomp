#include "triforce/acsocket_private.h"

#ifdef __MWERKS__
#pragma cplusplus on
#endif
#include "triforce/acsocket_staging.h"

#pragma push
/* fakematch (permuter): keeps each staged offset in the saved register used
 * by the board request. natural: compute the offset as each buffer is set up. */
#pragma opt_lifetimes off

#ifdef __cplusplus
extern "C"
#endif
s32 acBind(s32 s, const void* addr, s32 len) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);
    u32 off;
    u8* buf;

    if (addr == NULL || len > 0x40) {
        return -4;
    }
    if (k->ready == 0) {
        return -2;
    }
    sem = &State.sem;
    OSWaitSemaphore(sem);
    k->ready = 0;
    k->id = 0;
    k->result = 0;
    memset(&k->addrOff, 0, 0x10);
    OSSignalSemaphore(sem);
    buf = AcSocket_GetStagingBuffer(0, &off);
    off = k->bufAddr + off;
    memset(buf, 0, 0x40);
    memcpy(buf, addr, len);
    Net_DevWrite(Buf, k->bufAddr + State.bufOff, 0x40);
    k->cmd = 2;
    k->result = fn_80290644(s, State.devBase + off, len);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

/* The staged address follows the 32-bit length word. The board uses 32-bit
 * offsets, including when a host pointer is wider. */
static inline u32 AcceptAddressOffset(u32 base, u32 off) {
#ifdef __MWERKS__
    /* fakematch (permuter): byte pointer indexing keeps the +4 before the
     * board base addition. natural: base + sizeof(u32) + off. */
    return (u32)(((u8*)base + sizeof(u32)) + off);
#else
    return base + (u32)sizeof(u32) + off;
#endif
}

static inline s32 Accept(s32 s, void* addr, u32* len, u32* lenOut, u32* addrOut) {
    AcSock* k = SOCK(s);
    OSSemaphore* sem;
    u32 v;
    u32 base;

    if ((addr == NULL || len == NULL) && (addr != NULL || len != NULL)) {
        return -4;
    }
    if (k->ready == 0) {
        return -2;
    }
    sem = &State.sem;
    OSWaitSemaphore(sem);
    k->ready = 0;
    k->id = 0;
    k->result = 0;
    memset(&k->addrOff, 0, 0x10);
    OSSignalSemaphore(sem);
    if (addr == NULL) {
        *addrOut = 0;
        *lenOut = 0;
    } else {
        v = *len;
        base = k->bufAddr;
        AcSocket_GetStagingBuffer(0, lenOut);
        *lenOut = base + *lenOut;
        *(u32*)Buf = BSWAP32(v);
        *addrOut = AcceptAddressOffset(base, State.bufOff);
        memset(Buf + 4, 0, 0x40);
        Net_DevWrite(Buf, k->bufAddr + State.bufOff, 0x60);
    }
    k->addrOff = *addrOut;
    k->addr = addr;
    k->lenOff = *lenOut;
    k->len = len;
    k->cmd = 1;
    k->id = fn_80290810(8, s, State.devBase + *addrOut, State.devBase + *lenOut);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}

#ifdef __cplusplus
extern "C"
#endif
s32 acAccept(s32 s, void* addr, u32* len) {
    u32 addrOff;
    u32 lenOff;
    return Accept(s, addr, len, &lenOff, &addrOff);
}

#pragma pop
