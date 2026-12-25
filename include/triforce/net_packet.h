#ifndef TRIFORCE_NET_PACKET_H
#define TRIFORCE_NET_PACKET_H
#include <dolphin/types.h>

/* One 0x20-byte media board channel packet (NetChan rx/tx): request or
 * reply code, then the reply result and up to six arguments. */
typedef struct NetPacket {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 sub;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u32 result;
    /* 0x08 */ u32 arg[6];
} NetPacket;

/* Device masks for Net_FindDevice and the request functions: bit 0 is
 * always wanted, the sign bit searches from the last device (the network
 * board) instead of the first. */
#define NET_FIND_REVERSE 0x80000000

/* Socket commands of the media board: the number each acXxx wrapper stores
 * in its socket's cmd, and the high byte of the NetSock_XxxRequest packet's
 * request code (low byte 4). */
enum NetSockCommand {
    NETSOCK_ACCEPT = 1,
    NETSOCK_BIND = 2,
    NETSOCK_CLOSESOCKET = 3,
    NETSOCK_CONNECT = 4,
    NETSOCK_INET_ADDR = 6,
    NETSOCK_LISTEN = 8,
    NETSOCK_RECV = 9,
    NETSOCK_SEND = 10,
    NETSOCK_SOCKET = 11,
    NETSOCK_SELECT = 12,
    NETSOCK_SET_TIMEOUTS = 16,
    NETSOCK_GET_LAST_ERROR = 17,
    NETSOCK_MODIFY_MY_IPADDR = 21
};
#define NETSOCK_REQUEST(cmd) (((cmd) << 8) | 4)

/* A reply whose flags, read back byte-swapped, are this value failed. */
#define NET_REPLY_FAILED 0x8000

#endif
