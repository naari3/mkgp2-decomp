/* Triforce media board socket commands: each call sends a request packet on
 * a fresh channel and waits for the board's reply.
 *
 * Names: the request code is (command << 8) | 4, and the command is the
 * number the acXxx wrapper stores in its socket's `cmd` (acBind 2, acSocket
 * 11, acModifyMyIPaddr 21, ...), so NetSock_Xxx is what acXxx calls.
 * NetSock_XxxRequest only sends and returns the channel id; NetSock_Xxx also
 * waits for the reply. NetSys_* are the board queries AmSys makes: 0x101
 * version and 0x301 serial, of the media board (device mask 0) or the
 * network board (0x80000000), and 0x100, whose reply AmSys stores as its IP. */
#include <dolphin.h>
#include <string.h>

typedef struct NetPacket {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 sub;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u32 result;
    /* 0x08 */ u32 arg[6];
} NetPacket;

extern BOOL NetChan_HasReply(u8 id);
extern s32 NetChan_SetDevice(u8 id, u8 dev);
extern NetPacket* NetChan_GetTx(u8 id);
extern NetPacket* NetChan_GetRx(u8 id);
extern s32 NetChan_Free(u8 id);
extern u8 NetChan_Alloc(void);
extern s32 NetChan_Send(u8 id);
extern s32 Net_GetTimeout(void);
extern s32 Net_FindDevice(s32 mask, u8* out);

#define BSWAP16(v) ((((v) << 8) & 0xFF00) | (((v) >> 8) & 0xFF))
#define BSWAP32(v) (((v) << 24) | (((v) << 8) & 0xFF0000) | (((v) >> 8) & 0xFF00) | ((v) >> 24))

static inline s32 NetReply(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    ret = BSWAP32(p->result);
    NetChan_Free(id);
    return ret;
}

static inline s32 NetReplyRaw(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    ret = p->result;
    NetChan_Free(id);
    return ret;
}

static inline u8 NetRequest0(s32 mask, u16 cmd) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->id = id;
    p->sub = 0;
    p->flags = cmd;
    NetChan_Send(id);
    return id;
}

s32 NetSys_Request106(void) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetRequest0(8, 0x106);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_SocketRequest(s32 mask, u32 a0, u32 a1, u32 a2);

s32 NetSock_Socket(u32 a0, u32 a1, u32 a2) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_SocketRequest(8, a0, a1, a2);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

s32 NetSock_PollReply(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    ret = BSWAP32(p->result);
    NetChan_Free(id);
    return ret;
}

u8 NetSock_SocketRequest(s32 mask, u32 a0, u32 a1, u32 a2) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->id = id;
    p->sub = 0;
    p->flags = 0xB04;
    NetChan_Send(id);
    return id;
}

u8 NetSock_SetTimeOutsRequest(s32 mask, u32 a0, u32 a1, u32 a2, u32 a3);

s32 NetSock_SetTimeOuts(u32 a0, u32 a1, u32 a2, u32 a3) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_SetTimeOutsRequest(8, a0, a1, a2, a3);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_SetTimeOutsRequest(s32 mask, u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->arg[3] = BSWAP32(a3);
    p->id = id;
    p->sub = a0;
    p->flags = 0x1004;
    NetChan_Send(id);
    return id;
}

u8 NetSock_SendRequest(s32 mask, u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->arg[3] = BSWAP32(a3);
    p->id = id;
    p->sub = a0;
    p->flags = 0xA04;
    NetChan_Send(id);
    return id;
}

u8 NetSock_SelectRequest(s32 mask, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

s32 NetSock_Select(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_SelectRequest(8, a0, a1, a2, a3, a4);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_SelectRequest(s32 mask, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->arg[3] = BSWAP32(a3);
    p->arg[4] = BSWAP32(a4);
    p->id = id;
    p->sub = 0;
    p->flags = 0xC04;
    NetChan_Send(id);
    return id;
}

u8 NetSock_RecvRequest(s32 mask, u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->arg[3] = BSWAP32(a3);
    p->id = id;
    p->sub = a0;
    p->flags = 0x904;
    NetChan_Send(id);
    return id;
}

u8 NetSock_ModifyMyIPaddrRequest(s32 mask, u32 a0, u32 a1, u32 a2);

s32 NetSock_ModifyMyIPaddr(u32 a0, u32 a1, u32 a2) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_ModifyMyIPaddrRequest(8, a0, a1, a2);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_ModifyMyIPaddrRequest(s32 mask, u32 a0, u32 a1, u32 a2) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = a2;
    p->id = id;
    p->sub = 0;
    p->flags = 0x1504;
    NetChan_Send(id);
    return id;
}

u8 NetSock_ListenRequest(s32 mask, u32 a0, u32 a1);

s32 NetSock_Listen(u32 a0, u32 a1) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_ListenRequest(8, a0, a1);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_ListenRequest(s32 mask, u32 a0, u32 a1) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->id = id;
    p->sub = a0;
    p->flags = 0x804;
    NetChan_Send(id);
    return id;
}

u8 NetSock_InetAddrRequest(s32 mask, u32 a0, u32 a1);

s32 NetSock_InetAddr(u32 a0, u32 a1) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_InetAddrRequest(8, a0, a1);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReplyRaw(id);
}

u8 NetSock_InetAddrRequest(s32 mask, u32 a0, u32 a1) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->id = id;
    p->sub = 0;
    p->flags = 0x604;
    NetChan_Send(id);
    return id;
}

s32 NetSock_PollReplyRaw(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    ret = p->result;
    NetChan_Free(id);
    return ret;
}

u8 NetSock_GetLastErrorRequest(s32 mask, u32 a0);

s32 NetSock_GetLastError(u32 a0) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_GetLastErrorRequest(8, a0);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_GetLastErrorRequest(s32 mask, u32 a0) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->id = id;
    p->sub = a0;
    p->flags = 0x1104;
    NetChan_Send(id);
    return id;
}

u8 NetSock_ConnectRequest(s32 mask, u32 a0, u32 a1, u32 a2) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->id = id;
    p->sub = a0;
    p->flags = 0x404;
    NetChan_Send(id);
    return id;
}

u8 NetSock_ClosesocketRequest(s32 mask, u32 a0);

s32 NetSock_Closesocket(u32 a0) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_ClosesocketRequest(8, a0);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_ClosesocketRequest(s32 mask, u32 a0) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->id = id;
    p->sub = a0;
    p->flags = 0x304;
    NetChan_Send(id);
    return id;
}

u8 NetSock_BindRequest(s32 mask, u32 a0, u32 a1, u32 a2);

s32 NetSock_Bind(u32 a0, u32 a1, u32 a2) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_BindRequest(8, a0, a1, a2);

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return -6;
        }
    }
    return NetReply(id);
}

u8 NetSock_BindRequest(s32 mask, u32 a0, u32 a1, u32 a2) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->id = id;
    p->sub = a0;
    p->flags = 0x204;
    NetChan_Send(id);
    return id;
}

u8 NetSock_AcceptRequest(s32 mask, u32 a0, u32 a1, u32 a2) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = 0;
    p->arg[0] = BSWAP32(a0);
    p->arg[1] = BSWAP32(a1);
    p->arg[2] = BSWAP32(a2);
    p->id = id;
    p->sub = a0;
    p->flags = 0x104;
    NetChan_Send(id);
    return id;
}

s32 NetSys_GetNetSerial(char* out) {
    u8 id = NetRequest0(0x80000000, 0x301);
    NetPacket* p;

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (out == NULL) {
        return -4;
    }
    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    memcpy(out, &p->result, 0x10);
    out[0x10] = 0;
    NetChan_Free(id);
    return 0;
}

s32 NetSys_GetMediaSerial(char* out) {
    u8 id = NetRequest0(0, 0x301);
    NetPacket* p;

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (out == NULL) {
        return -4;
    }
    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    memcpy(out, &p->result, 0x10);
    out[0x10] = 0;
    NetChan_Free(id);
    return 0;
}

s32 NetSys_GetNetVersion(u16* a, u16* b) {
    u8 id = NetRequest0(0x80000000, 0x101);
    NetPacket* p;

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (a == NULL && b == NULL) {
        return -4;
    }
    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    if (a != NULL) {
        *a = BSWAP16(((u16*)&p->result)[0]);
    }
    if (b != NULL) {
        *b = BSWAP16(((u16*)&p->result)[1]);
    }
    NetChan_Free(id);
    return 0;
}

s32 NetSys_GetMediaVersion(u16* a, u16* b) {
    u8 id = NetRequest0(0, 0x101);
    NetPacket* p;

    if (id == 0) {
        return -2;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (a == NULL && b == NULL) {
        return -4;
    }
    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    if (a != NULL) {
        *a = BSWAP16(((u16*)&p->result)[0]);
    }
    if (b != NULL) {
        *b = BSWAP16(((u16*)&p->result)[1]);
    }
    NetChan_Free(id);
    return 0;
}

s32 NetSys_PollIpReply(u8 id, u32* out) {
    NetPacket* p;

    if (!NetChan_HasReply(id)) {
        return -5;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == 0x8000) {
        NetChan_Free(id);
        return -3;
    }
    if (out != NULL) {
        *out = BSWAP32(p->result);
    }
    NetChan_Free(id);
    return 0;
}

u8 NetSys_RequestIp(s32 mask, u32 a0) {
    u8 dev;
    u8 id;
    NetPacket* p;

    if (!Net_FindDevice(mask, &dev)) {
        return 0;
    }
    id = NetChan_Alloc();
    if (id == 0) {
        return id;
    }
    NetChan_SetDevice(id, dev);
    p = NetChan_GetTx(id);
    p->result = BSWAP32(a0);
    p->id = id;
    p->sub = 0;
    p->flags = 0x100;
    NetChan_Send(id);
    return id;
}
