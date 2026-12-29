/* acLib reset handling. */
#include "game/acLib.h"
#include "game/types/struct_copy.h"
#include "triforce/net_reset_state.h"
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXManage.h>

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
    void CopyFrom(const MediaRequest *src);
};

struct MediaRequestSlot {
    MediaRequest req;
    char pad10[0x1C];
};

/* The AM library and Triforce disc functions as acLib.cpp calls them (the
 * plain SDK ones come from the dolphin headers above). Several read
 * the results through other types than triforce/am*.h gives (AmCoin_PopEvent
 * as a MediaRequest, AmJvs_GetCoins' counters as ints), so the unit keeps
 * its own declarations. */
extern "C" {
NetResetState *Net_GetResetState(void);
void DVDCmd67Sync(void *info, int hot);
int AmSys_Shutdown(void);
void DIKey_Restore(void);
int AmJvs_GetCoins(unsigned char board, int *a, unsigned char *b);
int AmJvs_GetSwitches(unsigned char board, unsigned char **data, unsigned char *players, unsigned char *bits);
void AmCoin_UpdateChute(int id, unsigned char b, int a, unsigned int pressed);
int AmSys_IsReady(void);
int AmJvs_Update(void);
unsigned char AmJvs_GetNodeCount(void);
MediaRequest *AmCoin_PopEvent(void);
int AmJvs_DecCoin(unsigned char port, unsigned char arg, unsigned short len);
int AmSys_SaveCoinBackup(void);
int AmSys_IsStarted(void);
int AmSys_Update(void);
int acLibUpdateMedia(void);
int AcLib_PollBoardCoins(int board, int id);

extern MediaConfig g_mediaConfig;
extern unsigned int g_coinHistory[8];
extern unsigned int g_coinPulseTimers[32];
extern MediaRequestSlot g_mediaRequestSlot;
extern int g_acLibCoinInputDisabled;
extern int g_coinHistoryPos;
extern const char *g_acLibVersion;
int AmSys_Init(int a, int b, int c);
int AmJvs_InitStep(void);
int AmCoin_SetChuteModes(unsigned long mode1, unsigned long mode2);
}

extern "C" {
/* The banner (the original builds it from __DATE__ and __TIME__). */
const char *g_acLibVersion = "\nacLib Ver.0.76 Build:Feb  6 2007 22:36:18\n";
}

/* acLib media update, initialization and shared state. */

extern "C" {
MediaConfig g_mediaConfig;
unsigned int g_coinHistory[8];
unsigned int g_coinPulseTimers[32];
MediaRequestSlot g_mediaRequestSlot;
int g_acLibCoinInputDisabled;
int g_coinHistoryPos;
}

extern "C" void AcLib_DisableCoinInput(void) { g_acLibCoinInputDisabled = 1; }

/* Starts the AM system and the JVS chain (polling until it is up) and sets
 * the coin chutes by the number of I/O boards: one board, or two with the
 * second board's chute on port 1. Returns 0, or AmSys_Init's error. */
extern "C" int AcLib_Init(int a, int b, int c) {
    g_acLibCoinInputDisabled = 0;
    for (int i = 0; i < 8; i++) {
        g_coinHistory[i] = 0;
        g_coinPulseTimers[i] = 0;
    }
    g_coinHistoryPos = 0;
    if (g_acLibVersion == 0) {
        return 1;
    }
    memset(&g_mediaConfig, 0, sizeof(g_mediaConfig));
    g_mediaConfig.busy = a;
    int ret = AmSys_Init(a, b, c);
    if (ret != 0) {
        return ret;
    }
    while (AmJvs_InitStep() == 5) {
        volatile int wait = 1666600; /* a busy wait between JVS init steps */
        while (wait-- != 0) {
        }
    }
    int boards = AmJvs_GetNodeCount();
    switch (boards) {
    case 1:
        AmCoin_SetChuteModes(0x20, 0);
        g_mediaConfig.port0 = boards;
        break;
    case 0:
        break;
    case 2:
    default:
        AmCoin_SetChuteModes(0x10, 0x11);
        g_mediaConfig.port0 = boards;
        g_mediaConfig.port1 = boards - 1;
        break;
    }
    return 0;
}

extern "C" void AcLib_Shutdown(void) { AmSys_Shutdown(); }

inline void MediaRequest::CopyFrom(const MediaRequest *src) {
    state = src->state;
    STRUCT_COPY(&params, &src->params);
    len = src->len;
}

/* Takes the next media request from the queue and runs it. */
static void AcLib_RunMediaRequest(void) {
    if (g_mediaRequestSlot.req.state == 0) {
        MediaRequest *req = AmCoin_PopEvent();
        if (req == 0) {
            return;
        }
        g_mediaRequestSlot.req.CopyFrom(req);
    }
    {
        MediaRequest *cur = &g_mediaRequestSlot.req;
        switch (cur->state) {
        case 1: {
            int port;
            if (cur->params.port == 2) {
                port = g_mediaConfig.port1;
            } else {
                port = g_mediaConfig.port0;
            }
            if (AmJvs_DecCoin(port, cur->params.arg, cur->len) == 0) {
                cur->state = 0;
            }
            break;
        }
        case 2:
            break;
        }
    }
}

/* Once a frame: JVS, coin switches of up to two boards, one queued coin
 * request (decrementing a board's coin counter), the coin backup, and the
 * reset check. */
extern "C" int AcLib_Update(void) {
    if (AmSys_IsReady()) {
        AmJvs_Update();
        if (g_mediaConfig.busy == 0) {
            int boards = AmJvs_GetNodeCount();
            if (boards) {
                AcLib_PollBoardCoins(boards, 1);
                int second = boards - 1;
                if (second > 0) {
                    AcLib_PollBoardCoins((unsigned char)second, 2);
                }
            }
            AcLib_RunMediaRequest();
            AmSys_SaveCoinBackup();
        }
        if (AmSys_IsStarted()) {
            acLibUpdateMedia();
        }
        AmSys_Update();
    }
    return 0;
}

/* acLib JVS coin and service input polling. */
static void ReadCoinPulse(unsigned int service, unsigned int *counts, int channel, unsigned int &pressed) {
    unsigned int mask = 1u << channel;
    if (!(service & mask)) {
        if (counts[channel] != 0) {
            counts[channel]--;
            pressed |= mask;
        }
    } else {
        counts[channel] = 0;
    }
}

/* Reads the per-player coin (0x40) and service (0x80) switches of a board
 * into bits 4 and up. A coin switch that was on for the last 7 samples and
 * is now off counts as one coin, reported to the chute as 8 frames of
 * pulse unless the player's service switch is on. */
extern "C" int AcLib_PollBoardCoins(int board, int id) {
    int a;
    unsigned char *data;
    unsigned char b;
    unsigned char players;
    unsigned char bits;

    board = (unsigned char)board;
    if (AmJvs_GetCoins(board, &a, &b)) {
        return 1;
    }
    if (AmJvs_GetSwitches(board, &data, &players, &bits)) {
        return 1;
    }
    bits = (bits + 7) / 8;
    unsigned int coin = 0;
    unsigned int service = 0;
    for (unsigned int u = 0; u < players; u++) {
        unsigned char v = data[u * bits + 1];
        if (v & 0x40) {
            coin |= 1u << (u + 4);
        }
        if (v & 0x80) {
            service |= 1u << (u + 4);
        }
    }

    int prev;
    g_coinHistory[g_coinHistoryPos] = coin;
    if (++g_coinHistoryPos >= 8) {
        g_coinHistoryPos = 0;
    }
    long cur = g_coinHistoryPos;
    {
        int t = cur - 1;
        prev = 7;
        if (t >= 0) {
            prev = t;
        }
    }
    cur -= 2;
    for (int i = 0; i < 32; i++) {
        unsigned int mask = 1u << i;
        if (!(g_coinHistory[prev] & mask)) {
            int k = cur;
            int n = 7;
            for (int j = 0; j < 7; j++) {
                if (k < 0) {
                    k = 7;
                }
                if (g_coinHistory[k] & mask) {
                    n--;
                }
                k--;
            }
            if (n <= 0) {
                g_coinPulseTimers[i] = 8;
            }
        }
    }

    unsigned int pressed = 0;
    if (g_acLibCoinInputDisabled == 0) {
        for (int channel = 0; channel < 32; channel++) {
            ReadCoinPulse(service, g_coinPulseTimers, channel, pressed);
        }
    }
    AmCoin_UpdateChute(id, b, a, pressed);
    return 0;
}

/* On a reset request from the network board (or its error): asks the game's
 * onReset hook, then shuts everything down, blacks the screen and resets.
 * Both arms of the kind == 3 test reset the same way; only the DVD command
 * before differs. */
extern "C" int acLibUpdateMedia(void) {
    NetResetState *rs = Net_GetResetState();
    int reset = 0;
    unsigned int error;
    switch (rs->kind) {
    case 2:
    case 3:
        reset = 1;
        error = 0;
        break;
    default:
        if (rs->error != 0) {
            reset = 1;
            error = rs->error;
        }
        break;
    }
    if (reset) {
        char info[0x30];
        char msg[0x50];
        if (g_mediaConfig.onReset != 0 && g_mediaConfig.onReset(error) == 0) {
            return 0;
        }
        sprintf(msg, "acLibUpdateMedia - Reset request has come.[Error %d]\n", rs->error);
        OSReport(msg);
        memset(info, 0, sizeof(info));
        if (rs->kind == 3) {
            DVDCmd67Sync(info, 1);
        } else {
            DVDCmd67Sync(info, 0);
        }
        AmSys_Shutdown();
        DIKey_Restore();
        GXAbortFrame();
        VISetBlack(1);
        VIFlush();
        VIWaitForRetrace();
        if (rs->kind == 3) {
            OSResetSystem(0, 0, 0);
        } else {
            OSResetSystem(0, 0, 0);
        }
    }
    return 0;
}
