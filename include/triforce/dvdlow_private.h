#ifndef TRIFORCE_DVDLOW_PRIVATE_H
#define TRIFORCE_DVDLOW_PRIVATE_H
#include <dolphin/types.h>

/* The Triforce's extra DVD commands to the media board (dvdcmd.c queues
 * them, dvdlow.c's CommandChecker sends them). 0x67 takes one argument
 * whose meaning is not known (dvdcmd.c). */
enum {
    DVDCMD_MB_ID = 0x65,          /* the media board's id word */
    DVDCMD_MB_WRITE = 0x66,       /* DMA write to the media board */
    DVDCMD_MB_KEY_EXCHANGE = 0x68 /* a new DI command key (dikey.c) */
};

typedef struct DIKey {
    u32 cmd;
    u32 offset;
    u32 length;
} DIKey;

extern DIKey* __DIKey;
void DI_WriteEncodedCommand(u32 cmd, u32 offset, u32 length);
#endif
