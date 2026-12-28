#ifndef GAME_TYPES_COMMRING_H
#define GAME_TYPES_COMMRING_H

#include "game/types/bitfields.h"

/* One entry of the PCB communication ring (0xDC bytes; see
 * RingBuffer_Getters in src/game/PCBCheck.cpp). The host writes entry 0,
 * the clients read the entry at g_ringReadIdx. */

/* one human kart's inputs and published state (0x28 bytes) */
typedef struct CommKartSlot {
    /* 0x00 */ float steer;  /* the PcbBroadcast input sample: steering, accelerator, brake, buttons */
    /* 0x04 */ float accel;
    /* 0x08 */ float brake;
    /* 0x0C */ unsigned int held;
    /* 0x10 */ float pos[3];
    /* 0x1C */ float yaw;
    /* 0x20 */ unsigned short rouletteSlot;  /* next ItemSelect slot */
    /* 0x22 */ unsigned char lag;  /* inputs this kart is behind */
    /* 0x23 */ unsigned char pad23;
    /* 0x24 */ short rouletteResult;
    /* 0x26 */ unsigned char pad26[2];
} CommKartSlot;

/* one CPU kart's state, copied from g_aiItemSlots (0x18 bytes) */
typedef struct CommCpuSlot {
    /* 0x00 */ float pos[3];
    /* 0x0C */ float speed;
    /* 0x10 */ float accel;
    /* 0x14 */ short grantedItem;
    /* 0x16 */ signed char itemTarget;
    /* 0x17 */ signed char itemUse;
} CommCpuSlot;

/* Ranks of the karts, two per byte. */
typedef struct CommRankNibbles {
    BITFIELDS2(signed char kart0:4, signed char kart1:4)
    BITFIELDS2(signed char kart2:4, signed char kart3:4)
} CommRankNibbles;

typedef struct CommRingEntry {
    /* 0x00 */ CommKartSlot karts[4];
    /* 0xA0 */ CommCpuSlot cpus[2];
    /* 0xD0 */ float timeRemaining;
    /* 0xD4 */ CommRankNibbles rank;
    /* 0xD6 */ signed char lap[4];
    /* 0xDA */ unsigned char padDA[2];
} CommRingEntry;

#endif /* GAME_TYPES_COMMRING_H */
