/* Triforce media board socket API (ac* calls and their buffer helpers).
 * One unit again since 2026-12-03; it used to be 16 pieces. */
#include "triforce/acsocket_private.h"
#include "triforce/net_packet.h"
/* File settings: an unroll budget of 16 instructions and no live range
 * splitting. Five functions depend on the second one (the four that stage a
 * request in AcSocket_GetStagingBuffer and AcSock_WriteTxChunk's natural
 * form), none of the others changes with it. */
#pragma opt_unroll_instr_count 16
#pragma opt_lifetimes off

/* socket() on the network board; the board's result (a socket number or a
 * negative error), -2 while socket 0's slot is busy. The blocking ac* calls
 * (socket, timeouts, select, listen, inet_addr, last error, close, bind,
 * the IP address) work the same way. acSend, acRecv, acConnect and acAccept
 * only send their request and return 0: the result comes with
 * acPollResponse and acReadResponse. */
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
    k->cmd = NETSOCK_SOCKET;
    k->result = NetSock_Socket(domain, type, proto);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

/* Sets socket s's timeouts (milliseconds). Which of the three is which is
 * a guess: every caller passes the same value three times, and Dolphin's
 * emulation reads them as connect, send and receive instead. */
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
    k->cmd = NETSOCK_SET_TIMEOUTS;
    k->result = NetSock_SetTimeOuts(s, sendTimeout, recvTimeout, connectTimeout);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

/* Starts sending len bytes at off in the board's send buffer (fill it with
 * AcSock_WriteTxBuf first). -4 if the range is outside the buffer. */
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
    k->cmd = NETSOCK_SEND;
    k->id = NetSock_SendRequest(NET_DEV_SOCKETS, s, State.devBase + off, len, flags);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}

/* select(): copies the sets (32 bytes each) and the timeout to the board,
 * waits, and copies the sets back. -4 without any set. */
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
    k->cmd = NETSOCK_SELECT;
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

/* Writes the given sets and timeout one after the other into socket k's
 * board area and gives each one's board offset (0 for a missing one). */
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

/* Starts receiving up to len bytes to off in the board's receive buffer
 * (read them with AcSock_ReadRxBuf). */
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
    k->cmd = NETSOCK_RECV;
    k->id = NetSock_RecvRequest(NET_DEV_SOCKETS, s, State.devBase + off, len, flags);
    if (k->id == 0) {
        k->result = -2;
        OSWaitSemaphore(sem);
        k->ready = 1;
        OSSignalSemaphore(sem);
        return k->result;
    }
    return 0;
}

/* needed: the functions that stage a request read the board address through
 * a C++ data member pointer (acsocket_staging.h), so they are compiled as C++
 * (with extern "C" names); merging these regions or one for the whole file
 * changes the names or the code of the others. */
#ifdef __MWERKS__
#pragma cplusplus on
#endif
#include "triforce/acsocket_staging.h"

#ifdef __cplusplus
extern "C"
#endif
/* Sets the board's own IP address from the text ip. */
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
    k->cmd = NETSOCK_MODIFY_MY_IPADDR;
    k->result = NetSock_ModifyMyIPaddr(State.devBase + off, strlen(ip), mask);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* listen(). */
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
    k->cmd = NETSOCK_LISTEN;
    k->result = NetSock_Listen(s, backlog);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

#ifdef __MWERKS__
#pragma cplusplus on
#endif

#ifdef __cplusplus
extern "C"
#endif
/* inet_addr() of str, done by the board. */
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
    k->cmd = NETSOCK_INET_ADDR;
    k->result = NetSock_InetAddr(State.devBase + off, strlen(str));
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* Socket s's last error. */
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
    k->cmd = NETSOCK_GET_LAST_ERROR;
    k->result = NetSock_GetLastError(s);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

#ifdef __MWERKS__
#pragma cplusplus on
#endif

#ifdef __cplusplus
extern "C"
#endif
/* Starts connect() to the address addr (len bytes). */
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
    k->cmd = NETSOCK_CONNECT;
    k->id = NetSock_ConnectRequest(NET_DEV_SOCKETS, s, State.devBase + off, len);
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
#pragma cplusplus reset
#endif

/* closesocket(). */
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
    k->cmd = NETSOCK_CLOSESOCKET;
    k->result = NetSock_Closesocket(s);
    OSWaitSemaphore(sem);
    k->ready = 1;
    OSSignalSemaphore(sem);
    return k->result;
}

#ifdef __MWERKS__
#pragma cplusplus on
#endif

#ifdef __cplusplus
extern "C"
#endif
/* bind() to the address addr. */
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
    k->cmd = NETSOCK_BIND;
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

/* Starts accept(). With addr, the peer's address and its length come back
 * with acReadResponse. -4 if only one of addr and len is given. */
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
    k->cmd = NETSOCK_ACCEPT;
    k->id = NetSock_AcceptRequest(NET_DEV_SOCKETS, s, State.devBase + *addrOut, State.devBase + *lenOut);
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
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* Closes sockets 0-63; how many closes succeeded. */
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

/* "a.b.c.d" to an address in network order, without asking the board.
 * Missing parts stay as they were on the stack. */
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

/* Copies len bytes from src to off in the board's send buffer, in pieces
 * of at most 16 KB when they need the bounce buffer. The bytes copied. */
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

static inline u32 RoundUp32(u32 n) {
    return (n + 0x1F) & ~0x1Fu;
}

static inline void* TransmitBuffer(void* src, s32 misaligned) {
    void* buffer = src;
    if (misaligned) {
        buffer = TxBounce;
    }
    return buffer;
}

/* One piece of AcSock_WriteTxBuf: by DMA from src when src and off are
 * 32-byte aligned, otherwise through g_acSockTxBounce. -1 if it does not fit. */
s32 AcSock_WriteTxChunk(u8* src, u32 off, s32 len, s32 tx, s32 rx) {
    s32 misaligned;
    u32 deviceAddress;
    u32 transferSize;
    u8* buffer;
    u32 alignedOffset;

    if (tx) {
        misaligned = 0;
        if ((u32)src & 0x1F || off & 0x1F) {
            misaligned = 1;
        }
        buffer = TransmitBuffer(src, misaligned);
        alignedOffset = off & ~0x1Fu;
        deviceAddress = State.txOff + alignedOffset;
        transferSize = RoundUp32(off + len) - alignedOffset;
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

/* Copies len bytes at off in the board's receive buffer to dst, as
 * AcSock_WriteTxBuf. */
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

/* One piece of AcSock_ReadRxBuf. */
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

/* Whether socket s's request has finished (its result is then kept for
 * acReadResponse). Command 5, which this game never sends, keeps the
 * result as the board wrote it. */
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
        if (r != NETSOCK_ERR_PENDING) {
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

/* The result of socket s's last request (-2 while it runs). After accept
 * (and command 22, never sent here) also copies the peer's address and its
 * length to the caller's buffers, always at least 16 bytes. */
static inline s32 ReadResponse(s32 s) {
    AcSock* k = SOCK(s);
    u32 addrOff;

    if (k->ready != 1 || k->cmd == 0) {
        return -2;
    }
    addrOff = k->addrOff;
    if (addrOff != 0) {
        switch (k->cmd) {
        case NETSOCK_ACCEPT: {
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

/* Takes the board's socket memory layout (10 words: socket areas, staging
 * buffer, send and receive buffers) and makes all 64 sockets free. */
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

