#ifndef GAME_TYPES_PCBLINKSLOT_H
#define GAME_TYPES_PCBLINKSLOT_H

#include "game/types/bitfields.h"

/* A TCP connection of the cabinet link (TCPConn_*). Only observed fields. */
typedef struct TCPConn {
    unsigned char pad_00[0xC];
    int state;       /* 0: closed, 6: established (PCBCheck_ProcessLinks) */
    unsigned char pad_10[0x10];
    int recvRetries; /* the retry count TCPConnRecv uses */
    unsigned char pad_24[0x10];
    int portCycle;
    int closeCount;
} TCPConn;

/* The slot flags: byte view and the 16-bit view the cabinet id spans
 * (PCB_FLAGS_ID in pcb_link.h). */
typedef union PcbLinkFlags {
    struct {
        BITFIELDS7(unsigned char local:1, unsigned char reserved6:1, unsigned char polled:1, unsigned char receiving:1, unsigned char reserved3:1, unsigned char dirty:1, unsigned char reserved0:2)
        BITFIELDS2(unsigned char reserved7:1, unsigned char low:7)
    } byte;
    struct { BITFIELDS3(unsigned short upper:6, unsigned short id:3, unsigned short lower:7) } half;
} PcbLinkFlags;

/* One cabinet's link slot (PCBCheckRecv_bss_805A6154[4]): the received
 * header, a ring of 64 samples and the two connections to that cabinet. */
typedef struct PcbLinkSlot {
    union {
        unsigned int word;
        struct {
            BITFIELDS3(unsigned char unused7:1, unsigned char team:3, unsigned char unusedLow:4)
        } bits;
    } hdr;
    unsigned char header[0x28];
    unsigned char samples[64][0x28];
    TCPConn *primary;
    TCPConn *secondary;
    PcbLinkFlags flags; /* local: this cabinet's own slot */
    short timeout;
    signed char readIndex;
    signed char writeIndex;
    unsigned char pad_A3A[2];
} PcbLinkSlot;

#endif /* GAME_TYPES_PCBLINKSLOT_H */
