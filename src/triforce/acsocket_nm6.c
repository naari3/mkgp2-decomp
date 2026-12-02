#include "triforce/acsocket_private.h"

static inline u32 TransmitAddress(u32 alignedOffset) {
    u32 address = State.txOff + alignedOffset;
    return address;
}

static inline void* TransmitBuffer(void* src, s32 misaligned) {
    void* buffer = src;
    if (misaligned) {
        buffer = TxBounce;
    }
    return buffer;
}

s32 AcSock_WriteTxChunk(u8* src, u32 off, s32 len, s32 tx, s32 rx) {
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
        if ((misaligned && transferSize > 0x4000) || CheckRange(off, len, State.txSize)) {
            return -1;
        }
        if (misaligned) {
            memcpy(buffer + (off & 0x1F), src, len);
        }
        Net_DevWrite(buffer, deviceAddress, transferSize);
    } else {
        return -1;
    }
    return len;
}
