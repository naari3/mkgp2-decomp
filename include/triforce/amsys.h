#ifndef GAME_INCLUDE_TRIFORCE_AMSYS_H
#define GAME_INCLUDE_TRIFORCE_AMSYS_H

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */
/* What the AM system EEPROMs and the board report. */
typedef struct AmInfo {
    /* 0x00 */ unsigned char region[2];
    /* 0x02 */ unsigned char firmVer[2]; /* baseboard firmware (reply 0x15) */
    /* 0x04 */ unsigned char fpgaVer[2];  /* baseboard FPGA (reply 0x16) */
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

/* A firmware image for the board (AmOptions.firm). */
typedef struct AmFirm {
    /* 0x0 */ unsigned int size;
    /* 0x4 */ void *buf;
} AmFirm;

/* The options of AmSys_Init (AcLib_Init passes on the boot code's). */
typedef struct AmOptions {
    /* 0x00 */ unsigned char coinA;
    /* 0x01 */ unsigned char coinB;
    /* 0x02 */ unsigned char numCoin;
    /* 0x04 */ unsigned int coinCfg;
    /* 0x08 */ long clearCoin;
    /* 0x0C */ unsigned char keep;
    /* 0x10 */ AmFirm firm;
} AmOptions;

#ifdef __cplusplus
extern "C" {
#endif

struct AmInfo *AmSys_GetInfo(void);
long AmSys_Init(long mode, long netArg, AmOptions *opt);
int AmSys_IsStarted(void);
long AmSys_Update(void);
long AmSys_SaveCoinBackup(void);
long AmSys_Shutdown(void);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_TRIFORCE_AMSYS_H */
