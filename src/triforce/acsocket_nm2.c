#include "triforce/acsocket_private.h"

#ifdef __MWERKS__
#pragma cplusplus on
#endif
#include "triforce/acsocket_staging.h"

#pragma push
/* fakematch (permuter): keeps the prepared board offset in r29.
 * natural: compute the offset while preparing the IP request buffer. */
#pragma opt_lifetimes off
#ifdef __cplusplus
extern "C"
#endif
s32 acModifyMyIPaddr(const char* ip, s32 mask) {
    OSSemaphore* sem;
    AcSock* k = &State.sock[0];
    u32 off;
    u8* buf;

    if (ip == NULL) {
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
    memcpy(buf, ip, strlen(ip));
    Net_DevWrite(Buf, k->bufAddr + State.bufOff, 0x40);
    k->cmd = 21;
    k->result = NetSock_ModifyMyIPaddr(State.devBase + off, strlen(ip), mask);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}
#pragma pop

