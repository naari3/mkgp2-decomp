#ifndef TRIFORCE_ACSOCKET_PRIVATE_H
#define TRIFORCE_ACSOCKET_PRIVATE_H

/* Triforce media board BSD-style socket API (ac*). Each socket slot tracks
 * one outstanding board request; buffers are staged through board memory. */
#include <dolphin.h>
#include <string.h>

extern char* strtok(char* str, const char* delim);
extern long strtol(const char* str, char** end, int base);

typedef struct AcSock {
    /* 0x00 */ volatile s32 ready; /* volatile: acPollResponse reloads it for its return value */
    /* 0x04 */ u8 id;
    /* 0x05 */ u8 cmd;
    /* 0x08 */ s32 result;
    /* 0x0C */ u32 bufAddr;
    /* 0x10 */ u32 addrOff;
    /* 0x14 */ void* addr;
    /* 0x18 */ u32 lenOff;
    /* 0x1C */ u32* len;
} AcSock;

typedef struct AcState {
    /* 0x00 */ u32 sockBase;
    /* 0x04 */ u32 sockStride;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 devBase;
    /* 0x10 */ u32 bufOff;
    /* 0x14 */ u32 bufSize;
    /* 0x18 */ u32 txOff;
    /* 0x1C */ u32 txSize;
    /* 0x20 */ u32 rxOff;
    /* 0x24 */ u32 rxSize;
    /* 0x28 */ s32 alignTx;
    /* 0x2C */ s32 alignRx;
    /* 0x30 */ OSSemaphore sem;
    /* 0x3C */ AcSock sock[64];
} AcState;

extern void Net_DevWrite(void* buf, u32 addr, u32 len);
extern void Net_DevRead(u32 addr, void* buf, u32 len);
extern s32 NetSock_Socket(s32 domain, s32 type, s32 protocol);
extern s32 NetSock_PollReply(u8 id);
extern s32 NetSock_SetTimeOuts(s32 s, s32 sendTimeout, s32 recvTimeout, s32 connectTimeout);
extern u8 NetSock_SendRequest(s32 mask, s32 s, u32 buf, s32 len, s32 flags);
extern s32 NetSock_Select(s32 nfds, u32 readfds, u32 writefds, u32 exceptfds, u32 tv);
extern u8 NetSock_RecvRequest(s32 mask, s32 s, u32 buf, s32 len, s32 flags);
extern s32 NetSock_ModifyMyIPaddr(u32 addr, u32 len, s32 netmask);
extern s32 NetSock_Listen(s32 s, s32 backlog);
extern s32 NetSock_InetAddr(u32 str, u32 len);
extern s32 NetSock_PollReplyRaw(u8 id);
extern s32 NetSock_GetLastError(s32 s);
extern u8 NetSock_ConnectRequest(s32 mask, s32 s, u32 addr, u32 addrlen);
extern s32 NetSock_Closesocket(s32 s);
extern s32 NetSock_Bind(s32 s, u32 addr, u32 addrlen);
extern u8 NetSock_AcceptRequest(s32 mask, s32 s, u32 addr, u32 addrlen);

#define BSWAP32(v) (((v) << 24) | (((v) << 8) & 0xFF0000) | (((v) >> 8) & 0xFF00) | ((v) >> 24))

extern u8 g_acSockRxBounce[0x4000];
extern u8 g_acSockTxBounce[0x4000];
extern u8 g_acSockBuf[0x200];
extern AcState g_acSockState;
#define RxBounce g_acSockRxBounce
#define TxBounce g_acSockTxBounce
#define Buf g_acSockBuf
#define State g_acSockState

static inline u32 SockAddr(AcSock* k, u32 off) {
    return k->bufAddr + off;
}

static inline u32 BufDev(AcSock* k, s32 n) {
    return SockAddr(k, State.bufOff + n);
}

static inline u8* BufPtr(s32 n) {
    return Buf + n;
}

/* Out-of-range descriptors fall back to slot 0. */
#define SOCK(s) (&State.sock[(s) & -((u32)(s) <= 63)])

static inline s32 CheckRange(u32 off, int len, u32 size) {
    if (off >= size || off + len > size) {
        return -1;
    }
    return 0;
}

static inline void GetAlign(s32* tx, s32* rx) {
    if (tx != NULL) {
        *tx = State.alignTx;
    }
    if (rx != NULL) {
        *rx = State.alignRx;
    }
}

void AcSock_PackSelectSets(AcSock*, void*, u32*, void*, u32*, void*, u32*, void*, u32*);
s32 acClosesocket(s32);
s32 AcSock_WriteTxChunk(u8*, u32, s32, s32, s32);
s32 AcSock_ReadRxChunk(u32, u8*, s32, s32, s32);

#endif
