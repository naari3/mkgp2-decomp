#ifndef TRIFORCE_ACSOCKET_STAGING_H
#define TRIFORCE_ACSOCKET_STAGING_H

#include "triforce/acsocket_private.h"
#include <stddef.h>

struct AcIPRequest {
    u8 address[0x40];
};

static inline u8* AcSocket_GetStagingBuffer(s32 n, u32* off) {
#ifdef __MWERKS__
    /* fakematch (permuter): CW encodes a data member pointer as its byte
     * offset plus one. A local member pointer retains the zero-displacement add.
     * natural: calculate the board address of the IP field by its byte offset. */
    typedef u8 (AcIPRequest::*AddressField)[0x40];
    AddressField address = &AcIPRequest::address;
    *off = (u32)&(((AcIPRequest*)State.bufOff)->*address)[n];
#else
    *off = State.bufOff + (u32)offsetof(struct AcIPRequest, address) + n;
#endif
    return Buf + n;
}

#endif
