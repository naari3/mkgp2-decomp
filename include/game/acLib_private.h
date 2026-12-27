#ifndef GAME_ACLIB_PRIVATE_H
#define GAME_ACLIB_PRIVATE_H

#include "triforce/net_reset_state.h"


struct MediaConfig {
    int busy;
    unsigned char port0;
    unsigned char port1;
    char pad06[2];
    int (*onReset)(unsigned int error);
};

/* Request parameters are copied together between the state and length. */
struct MediaRequestParams {
    unsigned int port;
    unsigned int arg;
};

struct MediaRequest {
    unsigned int state;
    MediaRequestParams params;
    unsigned int len;
};

struct MediaRequestSlot {
    MediaRequest req;
    char pad10[0x1C];
};

/* The SDK and AM library functions as acLib.cpp calls them. Several read
 * the results through other types than triforce/am*.h gives (AmCoin_PopEvent
 * as a MediaRequest, AmJvs_GetCoins' counters as ints), so the unit keeps
 * its own declarations. */
extern "C" {
NetResetState *Net_GetResetState(void);
int sprintf(char *buf, const char *fmt, ...);
void OSReport(const char *fmt, ...);
void *memset(void *dst, int c, unsigned long n);
void DVDCmd67Sync(void *info, int hot);
void AmSys_Shutdown(void);
void DIKey_Restore(void);
void GXAbortFrame(void);
void VISetBlack(int black);
void VIFlush(void);
void VIWaitForRetrace(void);
void OSResetSystem(int reset, unsigned int code, int menu);
int AmJvs_GetCoins(unsigned char board, int *a, unsigned char *b);
int AmJvs_GetSwitches(unsigned char board, unsigned char **data, unsigned char *players, unsigned char *bits);
void AmCoin_UpdateChute(int id, unsigned char b, int a, unsigned int pressed);
int AmSys_IsReady(void);
void AmJvs_Update(void);
unsigned char AmJvs_GetNodeCount(void);
MediaRequest *AmCoin_PopEvent(void);
int AmJvs_DecCoin(unsigned char port, unsigned char arg, unsigned short len);
void AmSys_SaveCoinBackup(void);
int AmSys_IsStarted(void);
void AmSys_Update(void);
int acLibUpdateMedia(void);
int AcLib_PollBoardCoins(int board, int id);
}


extern "C" {
extern MediaConfig g_mediaConfig;
extern unsigned int g_coinHistory[8];
extern unsigned int g_coinPulseTimers[32];
extern MediaRequestSlot g_mediaRequestSlot;
extern int g_acLibCoinInputDisabled;
extern int g_coinHistoryPos;
extern const char *g_acLibVersion;
int AmSys_Init(int a, int b, int c);
int AmJvs_InitStep(void);
void AmCoin_SetChuteModes(int a, int b);
}

#endif
