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

#endif
