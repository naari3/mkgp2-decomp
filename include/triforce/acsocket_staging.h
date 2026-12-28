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
     * `&((T *)0)->address` forms.
     * 12-25: 5200 helper forms (index by value, pointer, reference or local,
     * five integer types) and 80 zero-valued index expressions: none keeps
     * the add of 0, the closest is acInetAddr 5 lines off,
     * with and without the file's `opt_lifetimes off`.
     * 12-25 (fable thread): 4900 forms with the offset, the index or a base
     * pointer as a local assigned twice, the helper taking the AcSock and
     * doing the whole sum, and the callers' `off` in one or two steps:
     * acInetAddr 3 lines off, always without the add of 0.
     * 12-28 (fable thread): the add of 0 also comes from a loop of one turn
     * whose index is folded after unrolling: `for (i = 1; i < 2; i++) *off =
     * base + (i - 1);` is exact in four users without the member pointer (and
     * without `opt_lifetimes off`). acAccept stays 16 lines off, and a loop of
     * one turn is no more natural than this, so it was not adopted. Counting
     * from 0, `while`/`do` loops, and rounding up to a local alignment of 1
     * (gives `rotlwi rN,rM,0`) do not give it. acAccept wants `+ 0` and `+ 4`
     * from one construct: look for something that walks the request's fields.
     * 12-28: not a file setting either (24 pragmas, 20 options and 13
     * compiler versions with `bufOff + n`), nor any of 41 C++ spellings
     * (member functions, references, base classes, array references,
     * wrapper structs) or 23 constants the compiler might fold late. */
    typedef u8 (AcIPRequest::*AddressField)[0x40];
    AddressField address = &AcIPRequest::address;
    *off = (u32)&(((AcIPRequest*)State.bufOff)->*address)[n];
#else
    *off = State.bufOff + (u32)offsetof(struct AcIPRequest, address) + n;
#endif
    return Buf + n;
}

#endif
