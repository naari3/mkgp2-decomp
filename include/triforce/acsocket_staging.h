#ifndef TRIFORCE_ACSOCKET_STAGING_H
#define TRIFORCE_ACSOCKET_STAGING_H

#include "triforce/acsocket_private.h"

/* Where word n of a request goes in the board's buffer (off, from the socket's
 * bufAddr); returns its place in the staging buffer Buf. */
static inline u8* AcSocket_GetStagingBuffer(s32 n, u32* off) {
    /* fakematch (add of zero): the loop. natural: State.bufOff + n * 4. The
     * target adds the 0 of word 0 in all five users (`addi rN,rM,0`), and the
     * compiler folds it away unless it comes out of an unrolled loop behind
     * a subtraction. Until 12-31 a data member pointer gave the add (MWCC
     * stores it as the offset plus one); this form is plain C and also gives
     * acAccept its second word.
     * Tried 12-24 to 12-28, about 10,000 forms without a loop: the offset by
     * value, pointer, reference and local, member and array accesses, offsetof,
     * 24 pragmas, 20 options, 13 compiler versions: none keeps the add.
     * 12-31: about 120 helpers, 2,700 combinations with acAccept's statements. As
     * good as this one: counting i from 1 to 2 or down to 0 and adding
     * i - 1. One instruction short: the words before n summed up, a running
     * position moved by the field's size, the distance of two pointers. */
    s32 i;
    u32 end = 0;

    for (i = 0; i <= n; i++) {
        end += sizeof(u32);
        *off = State.bufOff + (end - sizeof(u32));
    }
    return Buf + n * sizeof(u32);
}

#endif
