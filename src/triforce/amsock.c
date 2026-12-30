/* Triforce media board socket commands: each call sends a request packet on
 * a fresh channel and waits for the board's reply.
 *
 * Names: the request code is (command << 8) | 4, and the command is the
 * number the acXxx wrapper stores in its socket's `cmd` (acBind 2, acSocket
 * 11, acModifyMyIPaddr 21, ...), so NetSock_Xxx is what acXxx calls.
 * NetSock_XxxRequest only sends and returns the channel id; NetSock_Xxx also
 * waits for the reply. NetSys_* are the board queries AmSys makes: 0x101
 * version and 0x301 serial, of the media board (device mask 0) or the
 * network board (0x80000000), and 0x100, whose reply AmSys stores as its IP.
 * The board reads these codes little-endian: 0x301 is its 0x103 and 0x100
 * its 0x001 (Dolphin's GC-AM names: GetMediaBoardSerial, GetDIMMSize). */
#include <dolphin.h>
#include "triforce/amsock.h"
#include "triforce/amnet.h"
#include <string.h>

#include "triforce/net_packet.h"


#define BSWAP16(v) ((((v) << 8) & 0xFF00) | (((v) >> 8) & 0xFF))
#define BSWAP32(v) (((v) << 24) | (((v) << 8) & 0xFF0000) | (((v) >> 8) & 0xFF00) | ((v) >> 24))

/* The reply's result word, then the channel is freed. NETSOCK_ERR_PENDING
 * when there is no reply yet, NETSOCK_ERR_FAILED when the board failed it.
 * NetReplyRaw leaves the word as the board wrote it (byte-swapped). */
static inline s32 NetReply(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    ret = BSWAP32(p->result);
    NetChan_Free(id);
    return ret;
}

static inline s32 NetReplyRaw(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    ret = p->result;
    NetChan_Free(id);
    return ret;
}

/* Sends a request with no arguments to the first board matching mask; its
 * channel id, or 0. */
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

/* Request 0x106 (0x601 as the board reads it) to the first board with
 * sockets, waiting for the reply (-6 timeout). */
s32 NetSys_Request106(void) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetRequest0(NET_DEV_SOCKETS, 0x106);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_SocketRequest(s32 mask, u32 domain, u32 type, u32 protocol);

/* socket() on the network board. Each NetSock_ call below sends its request
 * to the board with device flag 8 and polls until the reply comes or the
 * timeout runs out: the result, -2 no free channel or board, -6 timeout. */
s32 NetSock_Socket(u32 domain, u32 type, u32 protocol) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_SocketRequest(NET_DEV_SOCKETS, domain, type, protocol);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

/* The reply to a request sent with a NetSock_*Request (as NetReply). */
s32 NetSock_PollReply(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    ret = BSWAP32(p->result);
    NetChan_Free(id);
    return ret;
}

/* Each NetSock_*Request only sends the request to the first board matching
 * mask and returns its channel id (0 if it could not), for acLib to poll. */
u8 NetSock_SocketRequest(s32 mask, u32 domain, u32 type, u32 protocol) {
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
    p->arg[0] = BSWAP32(domain);
    p->arg[1] = BSWAP32(type);
    p->arg[2] = BSWAP32(protocol);
    p->id = id;
    p->sub = 0;
    p->flags = NETSOCK_REQUEST(NETSOCK_SOCKET);
    NetChan_Send(id);
    return id;
}

u8 NetSock_SetTimeOutsRequest(s32 mask, u32 s, u32 sendTimeout, u32 recvTimeout, u32 connectTimeout);

/* Sets socket s's send, receive and connect timeouts. */
s32 NetSock_SetTimeOuts(u32 s, u32 sendTimeout, u32 recvTimeout, u32 connectTimeout) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_SetTimeOutsRequest(NET_DEV_SOCKETS, s, sendTimeout, recvTimeout, connectTimeout);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_SetTimeOutsRequest(s32 mask, u32 s, u32 sendTimeout, u32 recvTimeout, u32 connectTimeout) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(sendTimeout);
    p->arg[2] = BSWAP32(recvTimeout);
    p->arg[3] = BSWAP32(connectTimeout);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_SET_TIMEOUTS);
    NetChan_Send(id);
    return id;
}

/* send() of len bytes at buf (an address in the board's memory). */
u8 NetSock_SendRequest(s32 mask, u32 s, u32 buf, u32 len, u32 flags) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(buf);
    p->arg[2] = BSWAP32(len);
    p->arg[3] = BSWAP32(flags);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_SEND);
    NetChan_Send(id);
    return id;
}

u8 NetSock_SelectRequest(s32 mask, u32 nfds, u32 readfds, u32 writefds, u32 exceptfds, u32 tv);

/* select(); the sets and timeout are addresses in the board's memory. */
s32 NetSock_Select(u32 nfds, u32 readfds, u32 writefds, u32 exceptfds, u32 tv) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_SelectRequest(NET_DEV_SOCKETS, nfds, readfds, writefds, exceptfds, tv);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_SelectRequest(s32 mask, u32 nfds, u32 readfds, u32 writefds, u32 exceptfds, u32 tv) {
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
    p->arg[0] = BSWAP32(nfds);
    p->arg[1] = BSWAP32(readfds);
    p->arg[2] = BSWAP32(writefds);
    p->arg[3] = BSWAP32(exceptfds);
    p->arg[4] = BSWAP32(tv);
    p->id = id;
    p->sub = 0;
    p->flags = NETSOCK_REQUEST(NETSOCK_SELECT);
    NetChan_Send(id);
    return id;
}

/* recv() into buf (an address in the board's memory). */
u8 NetSock_RecvRequest(s32 mask, u32 s, u32 buf, u32 len, u32 flags) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(buf);
    p->arg[2] = BSWAP32(len);
    p->arg[3] = BSWAP32(flags);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_RECV);
    NetChan_Send(id);
    return id;
}

u8 NetSock_ModifyMyIPaddrRequest(s32 mask, u32 addr, u32 len, u32 netmask);

/* Sets the board's own IP address and netmask. */
s32 NetSock_ModifyMyIPaddr(u32 addr, u32 len, u32 netmask) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_ModifyMyIPaddrRequest(NET_DEV_SOCKETS, addr, len, netmask);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_ModifyMyIPaddrRequest(s32 mask, u32 addr, u32 len, u32 netmask) {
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
    p->arg[0] = BSWAP32(addr);
    p->arg[1] = BSWAP32(len);
    p->arg[2] = netmask; /* as its bytes (network order), not swapped */
    p->id = id;
    p->sub = 0;
    p->flags = NETSOCK_REQUEST(NETSOCK_MODIFY_MY_IPADDR);
    NetChan_Send(id);
    return id;
}

u8 NetSock_ListenRequest(s32 mask, u32 s, u32 backlog);

/* listen(). */
s32 NetSock_Listen(u32 s, u32 backlog) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_ListenRequest(NET_DEV_SOCKETS, s, backlog);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_ListenRequest(s32 mask, u32 s, u32 backlog) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(backlog);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_LISTEN);
    NetChan_Send(id);
    return id;
}

u8 NetSock_InetAddrRequest(s32 mask, u32 str, u32 len);

/* inet_addr() of the text at an address in the board's memory. */
s32 NetSock_InetAddr(u32 str, u32 len) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_InetAddrRequest(NET_DEV_SOCKETS, str, len);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReplyRaw(id);
}

u8 NetSock_InetAddrRequest(s32 mask, u32 str, u32 len) {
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
    p->arg[0] = BSWAP32(str);
    p->arg[1] = BSWAP32(len);
    p->id = id;
    p->sub = 0;
    p->flags = NETSOCK_REQUEST(NETSOCK_INET_ADDR);
    NetChan_Send(id);
    return id;
}

/* As NetSock_PollReply, the result as the board wrote it. */
s32 NetSock_PollReplyRaw(u8 id) {
    NetPacket* p;
    s32 ret;

    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    ret = p->result;
    NetChan_Free(id);
    return ret;
}

u8 NetSock_GetLastErrorRequest(s32 mask, u32 s);

/* Socket s's last error. */
s32 NetSock_GetLastError(u32 s) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_GetLastErrorRequest(NET_DEV_SOCKETS, s);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_GetLastErrorRequest(s32 mask, u32 s) {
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
    p->arg[0] = BSWAP32(s);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_GET_LAST_ERROR);
    NetChan_Send(id);
    return id;
}

/* connect(). */
u8 NetSock_ConnectRequest(s32 mask, u32 s, u32 addr, u32 addrlen) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(addr);
    p->arg[2] = BSWAP32(addrlen);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_CONNECT);
    NetChan_Send(id);
    return id;
}

u8 NetSock_ClosesocketRequest(s32 mask, u32 s);

/* closesocket(). */
s32 NetSock_Closesocket(u32 s) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_ClosesocketRequest(NET_DEV_SOCKETS, s);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_ClosesocketRequest(s32 mask, u32 s) {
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
    p->arg[0] = BSWAP32(s);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_CLOSESOCKET);
    NetChan_Send(id);
    return id;
}

u8 NetSock_BindRequest(s32 mask, u32 s, u32 addr, u32 addrlen);

/* bind(). */
s32 NetSock_Bind(u32 s, u32 addr, u32 addrlen) {
    volatile s32 timeout = Net_GetTimeout();
    u8 id = NetSock_BindRequest(NET_DEV_SOCKETS, s, addr, addrlen);

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
        if (timeout-- <= 0) {
            NetChan_Free(id);
            return NETSOCK_ERR_TIMEOUT;
        }
    }
    return NetReply(id);
}

u8 NetSock_BindRequest(s32 mask, u32 s, u32 addr, u32 addrlen) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(addr);
    p->arg[2] = BSWAP32(addrlen);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_BIND);
    NetChan_Send(id);
    return id;
}

/* accept(). */
u8 NetSock_AcceptRequest(s32 mask, u32 s, u32 addr, u32 addrlen) {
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
    p->arg[0] = BSWAP32(s);
    p->arg[1] = BSWAP32(addr);
    p->arg[2] = BSWAP32(addrlen);
    p->id = id;
    p->sub = s;
    p->flags = NETSOCK_REQUEST(NETSOCK_ACCEPT);
    NetChan_Send(id);
    return id;
}

/* The network board's serial (16 characters). The four NetSys_Get calls
 * wait for the reply with no timeout, and leave the channel open when out
 * is NULL (-4). */
s32 NetSys_GetNetSerial(char* out) {
    u8 id = NetRequest0(NET_FIND_REVERSE, 0x301);
    NetPacket* p;

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (out == NULL) {
        return NETSOCK_ERR_NO_BUFFER;
    }
    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    memcpy(out, &p->result, 0x10);
    out[0x10] = 0;
    NetChan_Free(id);
    return 0;
}

/* The media board's serial. */
s32 NetSys_GetMediaSerial(char* out) {
    u8 id = NetRequest0(0, 0x301);
    NetPacket* p;

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (out == NULL) {
        return NETSOCK_ERR_NO_BUFFER;
    }
    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    memcpy(out, &p->result, 0x10);
    out[0x10] = 0;
    NetChan_Free(id);
    return 0;
}

/* The network board's two version words. */
s32 NetSys_GetNetVersion(u16* a, u16* b) {
    u8 id = NetRequest0(NET_FIND_REVERSE, 0x101);
    NetPacket* p;

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (a == NULL && b == NULL) {
        return NETSOCK_ERR_NO_BUFFER;
    }
    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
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

/* The media board's two version words. */
s32 NetSys_GetMediaVersion(u16* a, u16* b) {
    u8 id = NetRequest0(0, 0x101);
    NetPacket* p;

    if (id == 0) {
        return NETSOCK_ERR_NO_CHANNEL;
    }
    while (!NetChan_HasReply(id)) {
    }
    if (a == NULL && b == NULL) {
        return NETSOCK_ERR_NO_BUFFER;
    }
    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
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

/* The board's IP address from the reply to NetSys_RequestIp. */
s32 NetSys_PollIpReply(u8 id, u32* out) {
    NetPacket* p;

    if (!NetChan_HasReply(id)) {
        return NETSOCK_ERR_PENDING;
    }
    p = NetChan_GetRx(id);
    if (BSWAP16(p->flags) == NET_REPLY_FAILED) {
        NetChan_Free(id);
        return NETSOCK_ERR_FAILED;
    }
    if (out != NULL) {
        *out = BSWAP32(p->result);
    }
    NetChan_Free(id);
    return 0;
}

/* Asks the first board matching mask for its IP address (request 0x100). */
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
