#ifndef GAME_INCLUDE_TRIFORCE_AMSYS_H
#define GAME_INCLUDE_TRIFORCE_AMSYS_H

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */
/* What the AM system EEPROMs and the board report. */
typedef struct AmInfo {
    /* 0x00 */ unsigned char region[2];
    /* 0x02 */ unsigned char jvsVer[2];
    /* 0x04 */ unsigned char jvsCmdVer[2];
    /* 0x06 */ unsigned char mbVer[2];
    /* 0x08 */ unsigned char gameId[8];
    /* 0x10 */ unsigned char commVer;
    /* 0x11 */ unsigned char unk11;
    /* 0x12 */ unsigned short boardId;
    /* 0x14 */ unsigned char netVer[2];
    /* 0x16 */ unsigned char pad16[2];
    /* 0x18 */ char serial[0x14];
    /* 0x2C */ char mbSerial[0x14];
    /* 0x40 */ unsigned char date[8];
    /* 0x48 */ char netSerial[0x14];
    /* 0x5C */ unsigned int unk5C;
} AmInfo;

#ifdef __cplusplus
extern "C" {
#endif

struct AmInfo *AmSys_GetInfo(void);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_TRIFORCE_AMSYS_H */
