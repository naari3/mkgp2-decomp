/* Triforce media board socket API (ac* calls and their buffer helpers).
 * One unit again since 2026-12-03; it used to be 16 pieces. */
#include "triforce/acsocket_private.h"
/* A file setting: the unit is built with an unroll budget of 16 instructions. */
#pragma opt_unroll_instr_count 16

s32 acSocket(s32 domain, s32 type, s32 proto) {
    OSSemaphore* sem;
    AcSock* k = &State.sock[0];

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
    k->cmd = 11;
    k->result = NetSock_Socket(domain, type, proto);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

s32 acSetTimeOuts(s32 s, s32 sendTimeout, s32 recvTimeout, s32 connectTimeout) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);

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
    k->cmd = 16;
    k->result = NetSock_SetTimeOuts(s, sendTimeout, recvTimeout, connectTimeout);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

s32 acSend(s32 s, u32 off, s32 len, s32 flags) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);

    if (CheckRange(off, len, State.txSize)) {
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
    off = State.txOff + off;
    k->cmd = 10;
    k->id = NetSock_SendRequest(8, s, State.devBase + off, len, flags);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}

s32 acSelect(s32 nfds, void* rd, void* wr, void* ex, void* tv) {
    u32 wrResult;
    u32 exResult;
    OSSemaphore* sem;
    AcSock* k = &State.sock[0];
    u32 rdOff;
    u32 wrOff;
    u32 exOff;
    u32 tvOff;
    u32 base;
    u32 rdResult;

    if (rd == NULL && wr == NULL && ex == NULL) {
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
    AcSock_PackSelectSets(k, rd, &rdOff, wr, &wrOff, ex, &exOff, tv, &tvOff);
    k->cmd = 12;
    k->result = NetSock_Select(nfds, State.devBase + rdOff, State.devBase + wrOff, State.devBase + exOff,
                            State.devBase + tvOff);
    if (!(k->result & 0x80000000)) {
        exResult = exOff;
        wrResult = wrOff;
        rdResult = rdOff;
        if (rd != NULL || wr != NULL || ex != NULL) {
            base = k->bufAddr + State.bufOff;
            Net_DevRead(base, Buf, State.bufSize);
            if (rd != NULL) {
                memcpy(rd, Buf + rdResult - base, 0x20);
            }
            if (wr != NULL) {
                memcpy(wr, Buf + wrResult - base, 0x20);
            }
            if (ex != NULL) {
                memcpy(ex, Buf + exResult - base, 0x20);
            }
        }
    }
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

void AcSock_PackSelectSets(AcSock* k, void* rd, u32* rdOff, void* wr, u32* wrOff, void* ex, u32* exOff,
                 void* tv, u32* tvOff) {
    s32 n = 0;

    if (rd != NULL) {
        *rdOff = k->bufAddr + State.bufOff;
        memcpy(Buf, rd, 0x20);
        n = 0x20;
    } else {
        *rdOff = 0;
    }
    if (wr != NULL) {
        *wrOff = k->bufAddr + State.bufOff + n;
        memcpy(Buf + n, wr, 0x20);
        n += 0x20;
    } else {
        *wrOff = 0;
    }
    if (ex != NULL) {
        *exOff = k->bufAddr + State.bufOff + n;
        memcpy(Buf + n, ex, 0x20);
        n += 0x20;
    } else {
        *exOff = 0;
    }
    if (tv != NULL) {
        *tvOff = k->bufAddr + State.bufOff + n;
        memcpy(Buf + n, tv, 8);
        n += 8;
    } else {
        *tvOff = 0;
    }
    if (n > 0) {
        Net_DevWrite(Buf, k->bufAddr + State.bufOff, (n + 0x1F) & ~0x1F);
    }
}

s32 acRecv(s32 s, u32 off, s32 len, s32 flags) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);

    if (CheckRange(off, len, State.rxSize)) {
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
    off = State.rxOff + off;
    k->cmd = 9;
    k->id = NetSock_RecvRequest(8, s, State.devBase + off, len, flags);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}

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
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

s32 acListen(s32 s, s32 backlog) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);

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
    k->cmd = 8;
    k->result = NetSock_Listen(s, backlog);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

#ifdef __MWERKS__
#pragma cplusplus on
#endif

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
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

s32 acGetLastError(s32 s) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);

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
    k->cmd = 17;
    k->result = NetSock_GetLastError(s);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

#ifdef __MWERKS__
#pragma cplusplus on
#endif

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
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

s32 acClosesocket(s32 s) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);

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
    k->cmd = 3;
    k->result = NetSock_Closesocket(s);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

#ifdef __MWERKS__
#pragma cplusplus on
#endif

#pragma push
/* fakematch (permuter): keeps each staged offset in the saved register used
 * by the board request. natural: compute the offset as each buffer is set up. */
#pragma opt_lifetimes off

#ifdef __cplusplus
extern "C"
#endif
s32 acBind(s32 s, const void* addr, s32 len) {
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
    k->cmd = 2;
    k->result = NetSock_Bind(s, State.devBase + off, len);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

/* The staged accept request: the 32-bit length word, then the address. */
struct AcAcceptRequest {
    u32 length;
    u8 address[0x40];
};

/* Board address of the request's address field. The board uses 32-bit
 * offsets, including when a host pointer is wider. */
static inline u32 AcceptAddressOffset(u32 base, u32 off) {
#ifdef __MWERKS__
    return (u32)((struct AcAcceptRequest*)(base + off))->address;
#else
    return base + (u32)sizeof(u32) + off;
#endif
}

static inline s32 Accept(s32 s, void* addr, u32* len, u32* lenOut, u32* addrOut) {
    AcSock* k = SOCK(s);
    OSSemaphore* sem;
    u32 v;
    u32 base;

    if ((addr == NULL || len == NULL) && (addr != NULL || len != NULL)) {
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
    if (addr == NULL) {
        *addrOut = 0;
        *lenOut = 0;
    } else {
        v = *len;
        base = k->bufAddr;
        AcSocket_GetStagingBuffer(0, lenOut);
        *lenOut = base + *lenOut;
        *(u32*)Buf = BSWAP32(v);
        *addrOut = AcceptAddressOffset(base, State.bufOff);
        memset(Buf + 4, 0, 0x40);
        Net_DevWrite(Buf, k->bufAddr + State.bufOff, 0x60);
    }
    k->addrOff = *addrOut;
    k->addr = addr;
    k->lenOff = *lenOut;
    k->len = len;
    k->cmd = 1;
    k->id = NetSock_AcceptRequest(8, s, State.devBase + *addrOut, State.devBase + *lenOut);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}

#ifdef __cplusplus
extern "C"
#endif
s32 acAccept(s32 s, void* addr, u32* len) {
    u32 addrOff;
    u32 lenOff;
    return Accept(s, addr, len, &lenOff, &addrOff);
}
#pragma pop
#ifdef __MWERKS__
#pragma cplusplus reset
#endif


s32 AcSock_CloseAll(void) {
    s32 i;
    s32 n = 0;

    for (i = 0; i < 64; i++) {
        if (!(acClosesocket(i) & 0x80000000)) {
            n++;
        }
    }
    return n;
}

u32 AcSock_InetAddr(const char* str) {
    u8 ip[4];
    char buf[0x20];
    char* tok;
    u8* p;
    s32 i;

    strncpy(buf, str, 0x1F);
    tok = strtok(buf, " \011\012.");
    p = ip;
    for (i = 0; i < 4; i++, p++) {
        if (tok == NULL) {
            break;
        }
        *p = strtol(tok, NULL, 10);
        tok = strtok(NULL, " \011\012.");
    }
    return *(u32*)ip;
}

s32 AcSock_WriteTxBuf(u8* src, u32 off, s32 len) {
    s32 tx;
    s32 rx;
    s32 total = 0;
    s32 n;
    s32 r;

    GetAlign(&tx, &rx);
    while (len > 0) {
        n = len;
        if (tx) {
            if (((u32)src & 0x1F || off & 0x1F) && ((off + len + 0x1F) & ~0x1F) - (off & ~0x1F) > 0x4000) {
                n = 0x4000 - (off & 0x1F);
            }
        } else if (((u32)src & 0x1F || off & 0x1F) && ((off + len + 1) & ~1) - (off & ~1) > 0x4000) {
            n = 0x4000 - (off & 1);
        }
        r = AcSock_WriteTxChunk(src, off, n, tx, rx);
        if (r == -1) {
            break;
        }
        total += r;
        off += r;
        src += r;
        len -= r;
    }
    return total;
}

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

s32 AcSock_ReadRxBuf(u32 off, u8* dst, s32 len) {
    s32 tx;
    s32 rx;
    s32 total = 0;
    s32 n;
    s32 r;

    GetAlign(&tx, &rx);
    while (len > 0) {
        n = len;
        if (tx) {
            if (((u32)dst & 0x1F || off & 0x1F) && ((off + len + 0x1F) & ~0x1F) - (off & ~0x1F) > 0x4000) {
                n = 0x4000 - (off & 0x1F);
            }
        } else if (((u32)dst & 0x1F || off & 0x1F) && ((off + len + 1) & ~1) - (off & ~1) > 0x4000) {
            n = 0x4000 - (off & 1);
        }
        r = AcSock_ReadRxChunk(off, dst, n, tx, rx);
        if (r == -1) {
            break;
        }
        total += r;
        off += r;
        dst += r;
        len -= r;
    }
    return total;
}

/* MWCC lays these zero-initialized objects out in declaration order in C++.
 * The transport functions that follow use the SDK's C compiler mode. */
#ifdef __MWERKS__
#pragma cplusplus on
extern "C" {
#endif
u8 g_acSockRxBounce[0x4000] ATTRIBUTE_ALIGN(32);
u8 g_acSockTxBounce[0x4000] ATTRIBUTE_ALIGN(32);
u8 g_acSockBuf[0x200] ATTRIBUTE_ALIGN(32);
AcState g_acSockState;
#ifdef __MWERKS__
}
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
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

s32 acPollResponse(s32 s) {
    OSSemaphore* sem;
    AcSock* k = SOCK(s);
    s32 r;

    if (k->id != 0) {
        if (k->cmd == 5) {
            r = NetSock_PollReplyRaw(k->id);
        } else {
            r = NetSock_PollReply(k->id);
        }
        if (r != -5) {
            sem = &State.sem;
            OSWaitSemaphore(sem);
            k->ready = 1;
            k->id = 0;
            k->result = r;
            OSSignalSemaphore(sem);
        }
    }
    return k->ready;
}

static inline s32 ReadResponse(s32 s) {
    AcSock* k = SOCK(s);
    u32 addrOff;

    if (k->ready != 1 || k->cmd == 0) {
        return -2;
    }
    addrOff = k->addrOff;
    if (addrOff != 0) {
        switch (k->cmd) {
        case 1: {
            void* addr;
            u32* len;
            u32 base;
            u32 lenOff;
            u32 n;
            addr = k->addr;
            len = k->len;
            lenOff = k->lenOff;
            if (addr != NULL) {
                base = k->bufAddr + State.bufOff;
                Net_DevRead(base, Buf, State.bufSize);
                n = 0x10;
                *len = BSWAP32(*(u32*)(Buf + lenOff - base));
                if (*len >= 0x10) {
                    n = *len;
                }
                memcpy(addr, Buf + addrOff - base, n);
            }
            break;
        }
        case 22: {
            void* addr;
            u32* len;
            u32 base;
            u32 lenOff;
            u32 n;
            addr = k->addr;
            len = k->len;
            lenOff = k->lenOff;
            if (addr != NULL) {
                base = k->bufAddr + State.bufOff;
                Net_DevRead(base, Buf, State.bufSize);
                n = 0x10;
                *len = BSWAP32(*(u32*)(Buf + lenOff - base));
                if (*len >= 0x10) {
                    n = *len;
                }
                memcpy(addr, Buf + addrOff - base, n);
            }
            break;
        }
        }
    }
    return k->result;
}

s32 acReadResponse(s32 s) {
    return ReadResponse(s);
}

static inline void InitSocket(s32 i) {
    AcSock* k = SOCK(i);
    k->ready = 1;
    k->bufAddr = State.sockBase + i * State.sockStride;
}

static inline s32 InitSockets(u32* cfg) {
    s32 i;

    memset(&State, 0, sizeof(AcState));
    OSInitSemaphore(&State.sem, 1);
    State.sockBase = cfg[0];
    State.sockStride = cfg[1];
    State.unk08 = cfg[2];
    State.devBase = cfg[3];
    State.bufOff = cfg[4];
    State.bufSize = cfg[5];
    State.txOff = cfg[6];
    State.txSize = cfg[7];
    State.rxOff = cfg[8];
    State.rxSize = cfg[9];
    State.alignTx = 1;
    State.alignRx = 1;
    for (i = 0; i < 64; i++) {
        InitSocket(i);
    }
    return 0;
}

/* The 4x unroll is the compiler's (budget 16 instructions); the source loop is
 * one socket per iteration. Backend LICM (CodeMotion.c maymove) only hoists
 * the `li 1` / `li 63` constants while the loop body is <= 25 instructions,
 * i.e. before the unroll. The budget is the unit's setting, at the top. */
s32 AcSock_Init(u32* cfg) {
    return InitSockets(cfg);
}

