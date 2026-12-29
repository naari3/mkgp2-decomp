#ifndef TRIFORCE_NET_RESET_STATE_H
#define TRIFORCE_NET_RESET_STATE_H

/* The block the media board reads and writes through the AmSrv commands
 * (Net_GetResetState). acLibUpdateMedia polls kind and error for a reset
 * request; AmSrv_ReadStateWord(i) returns the word at 0x08 + 4 * i.
 * Plain C types: acLib.cpp includes this without the SDK headers. */
typedef struct NetResetState {
    /* 0x00 */ unsigned long status;  /* Net_Init's argument, echoed in replies */
    /* 0x04 */ unsigned long memBase; /* AmSrv_SetMemBase; base of the memory commands */
    /* 0x08 */ void* shared[4];       /* Net_SetSharedBlock: 0 coin stats, 1 AmInfo */
    /* 0x18 */ unsigned short kind;   /* 2, 3: reset requested (3 = with media) */
    /* 0x1A */ unsigned char pad1A[2];
    /* 0x1C */ unsigned long error;   /* AmSrv_SetResetError */
    /* 0x20 */ unsigned long word20;
    /* 0x24 */ unsigned long word24;  /* AmSrv_SetStateWords9And10 */
    /* 0x28 */ unsigned long word28;
} NetResetState;

#endif
