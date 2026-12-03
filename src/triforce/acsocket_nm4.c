#include "triforce/acsocket_private.h"

#ifdef __MWERKS__
#pragma cplusplus on
#endif
#include "triforce/acsocket_staging.h"

/* fakematch (permuter): keep the staged offset in a saved register.
 * natural: compute the board address while clearing the staging buffer. */
#pragma push
#pragma opt_lifetimes off
#ifdef __cplusplus
extern "C"
#endif
s32 acConnect(s32 s, const void* addr, s32 len) {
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
    k->cmd = 4;
    k->id = NetSock_ConnectRequest(8, s, State.devBase + off, len);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}
#pragma pop
