#include "triforce/acsocket_private.h"

static inline u32 TransmitAddress(u32 alignedOffset) {
    u32 address = State.txOff + alignedOffset;
    return address;
}

/* fakematch (hand): natural code is CheckRange(off, len, State.txSize).
 * Using unsigned int for the byte offset keeps the original signed
 * length register available for the range check and for memcpy. */
static inline s32 CheckTransmitRange(unsigned int off, int len, u32 limit) {
    if (off >= limit || off + len > limit) {
        return -1;
    }
    return 0;
}

static inline void* TransmitBuffer(void* src, s32 misaligned) {
    void* buffer = src;
    if (misaligned) {
        buffer = TxBounce;
    }
    return buffer;
}

s32 fn_80292AD8(u8* src, u32 off, s32 len, s32 tx, s32 rx) {
    s32 misaligned;
    u32 deviceAddress;
    u32 transferSize;
    u8* buffer;
    u32 alignedOffset;
    u32 end;

    if (tx) {
        misaligned = 0;
        if ((u32)src & 0x1F || off & 0x1F) {
            misaligned = 1;
        }
        buffer = TransmitBuffer(src, misaligned);
        alignedOffset = off & ~0x1Fu;
        deviceAddress = TransmitAddress(alignedOffset);
        transferSize = (u32)len + 0x1F;
        end = off + transferSize;
        transferSize = (end & ~0x1Fu) - alignedOffset;
        if ((misaligned && transferSize > 0x4000) || CheckTransmitRange(off, len, State.txSize)) {
            return -1;
        }
        if (misaligned) {
            memcpy(buffer + (off & 0x1F), src, len);
        }
        fn_8028D530(buffer, deviceAddress, transferSize);
    } else {
        return -1;
    }
    return len;
}
