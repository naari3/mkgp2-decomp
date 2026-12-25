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
     * natural: calculate the board address of the IP field by its byte offset.
     * Tried 12-24, all lose the `addi rN, rM, 0` (one instruction short in
     * all five users): `State.bufOff + n` with n = 0 from the caller or a
     * local, `&req->address[n]`, `req->address + n`, `&req->address`,
     * `&p[n]` through a u8 pointer, `&req[n]`, offsetof and the
     * `&((T *)0)->address` forms. Without `opt_lifetimes off` in the four
     * users this form leaves acBind, acConnect and acInetAddr 2 lines
     * off each and acModifyMyIPaddr 15: `off = k->bufAddr + off` starts a
     * new live range, which opt_lifetimes splits off (one SplitOffRange
     * temp in the trace; the staged value then sits in r5). Written
     * `off = off + k->bufAddr` or `off += k->bufAddr` there is no split
     * and all four are 1 line off without the pragma: `add rN, rN, r0`
     * where the target has `add rN, r0, rN`. The base in a local read
     * before the helper, the offset as a `u8 *` with its own helper, and a
     * helper that returns the offset (7 lines) do not turn the operands.
     * 12-25: 5200 helper forms (index by value, pointer, reference or local,
     * five integer types) and 80 zero-valued index expressions: none keeps
     * the add of 0, the closest is acInetAddr 5 lines off. */
    typedef u8 (AcIPRequest::*AddressField)[0x40];
    AddressField address = &AcIPRequest::address;
    *off = (u32)&(((AcIPRequest*)State.bufOff)->*address)[n];
#else
    *off = State.bufOff + (u32)offsetof(struct AcIPRequest, address) + n;
#endif
    return Buf + n;
}

#endif
