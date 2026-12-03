#include "triforce/acsocket_private.h"

#ifdef __MWERKS__
#pragma cplusplus on
#endif
#include "triforce/acsocket_staging.h"

/* fakematch (permuter): keep the staged offset in r26 across the board call.
 * natural: compute the board address while clearing the staging buffer. */
#pragma push
#pragma opt_lifetimes off
#ifdef __cplusplus
extern "C"
#endif
s32 acInetAddr(const char* str) {
    OSSemaphore* sem;
    AcSock* k = &State.sock[0];
    u32 off;
    u8* buf;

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
    memcpy(buf, str, strlen(str));
    Net_DevWrite(Buf, k->bufAddr + State.bufOff, 0x40);
    k->cmd = 6;
    k->result = NetSock_InetAddr(State.devBase + off, strlen(str));
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}
#pragma pop
