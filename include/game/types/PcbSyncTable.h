#ifndef GAME_TYPES_PCBSYNCTABLE_H
#define GAME_TYPES_PCBSYNCTABLE_H

#include "game/types/PcbLinkSlot.h"

/* The host's sync table (PCBCheck.cpp, g_pcbSyncTable; message 5 carries
 * it): the sync target and role of each cabinet, and its countdown. */
struct PcbSyncTable {
    /* 0x00 */ unsigned char scenes[LINK_PCBS];
    /* 0x04 */ unsigned char roles[LINK_PCBS];
    /* 0x08 */ float timers[LINK_PCBS];
    /* 0x18 */ unsigned char ready;
    /* 0x19 */ unsigned char pad_19[3];
};

#endif /* GAME_TYPES_PCBSYNCTABLE_H */
