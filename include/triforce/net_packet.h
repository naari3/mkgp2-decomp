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

/* NetDev.flags, which the masks are matched against. Bit 2 (4) is set only
 * for media board 0x21; what it means is not known. */
#define NET_DEV_READY 1   /* Net_SetupDevice is done */
#define NET_DEV_GREETED 2 /* the board's first packet (0x180) has come */
#define NET_DEV_SOCKETS 8 /* has the socket and link tables (0x21, 0xA9) */

/* Socket commands of the media board: the number each acXxx wrapper stores
 * in its socket's cmd, and the high byte of the NetSock_XxxRequest packet's
 * request code (low byte 4). The board reads the 16-bit code little-endian,
 * so (cmd << 8) | 4 arrives as 0x400 + cmd: Dolphin's GC-AM log names
 * 0x401 Accept up to 0x415 ModifyMyIPaddr in this order. */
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

/* The NetSock_* functions' own errors (amsock.c); anything else is the
 * board's result word. */
#define NETSOCK_ERR_NO_CHANNEL -2 /* no free channel for the request */
#define NETSOCK_ERR_FAILED -3     /* the board failed the request (NET_REPLY_FAILED) */
#define NETSOCK_ERR_NO_BUFFER -4  /* the caller gave no buffer for the reply */
#define NETSOCK_ERR_PENDING -5    /* no reply yet */
#define NETSOCK_ERR_TIMEOUT -6    /* the wait for the reply ran out */

#endif
