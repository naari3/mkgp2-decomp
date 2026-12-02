#include "triforce/acsocket_private.h"

/* MWCC lays these zero-initialized objects out in declaration order in C++.
 * The transport functions that follow use the SDK's C compiler mode. */
#ifdef __MWERKS__
#pragma cplusplus on
extern "C" {
#endif
u8 acsocket_nm7_bss_806992A0[0x4000] ATTRIBUTE_ALIGN(32);
u8 acsocket_nm6_bss_8069D2A0[0x4000] ATTRIBUTE_ALIGN(32);
u8 acsocket_nm7_bss_806A12A0[0x200] ATTRIBUTE_ALIGN(32);
AcState acsocket_nm7_bss_806A14A0;
#ifdef __MWERKS__
}
#pragma cplusplus off
#endif

static inline u8* ReceiveBuffer(u8* dst, u32 off, s32 mis, u32* al) {
    u8* p = dst;
    *al = off & ~0x1F;
    if (mis) {
        p = RxBounce;
    }
    return p;
}

s32 AcSock_ReadRxChunk(u32 off, u8* dst, s32 len, s32 tx, s32 rx) {
    s32 mis;
    u8* p;
    u32 al;
    u32 dev;
    u32 size;
    u32 end;

    if (tx) {
        mis = 0;
        if ((u32)dst & 0x1F || off & 0x1F) {
            mis = 1;
        }
        p = (u8*)(void*)ReceiveBuffer(dst, off, mis, &al);
        dev = State.rxOff + al;
        end = (u32)len + 0x1F;
        end = off + end;
        size = (end & ~0x1F) - al;
        if ((mis && size > 0x4000) || CheckRange(off, len, State.rxSize)) {
            return -1;
        }
        Net_DevRead(dev, p, size);
        if (mis) {
            memcpy(dst, p + (off & 0x1F), len);
        }
    } else {
        return -1;
    }
    return len;
}
