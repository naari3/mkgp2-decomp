/* ---- acLib.cpp ---- */
/* acLib reset handling. */
#include "game/acLib_private.h"

extern "C" {
/* The banner (the original builds it from __DATE__ and __TIME__). */
const char *g_acLibVersion = "\nacLib Ver.0.76 Build:Feb  6 2007 22:36:18\n";
}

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

/* ---- acLib_nm1.cpp ---- */
/* acLib JVS coin and service input polling. */
#include "game/acLib_private.h"

static inline void ReadCoinPulse(unsigned int service, unsigned int *counts, int channel, unsigned int &pressed) {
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

extern "C" int AcLib_PollBoardCoins(int board, int id) {
    int a;
    unsigned char *data;
    unsigned char b;
    unsigned char players;
    unsigned char bits;
    unsigned int coin;
    unsigned int u;
    unsigned int service;
    unsigned int pressed;

    board = (unsigned char)board;
    if (AmJvs_GetCoins(board, &a, &b)) {
        return 1;
    }
    if (AmJvs_GetSwitches(board, &data, &players, &bits)) {
        return 1;
    }
    bits = (bits + 7) / 8;
    coin = 0;
    service = 0;
    for (u = 0; u < players; u++) {
        unsigned char v = data[u * bits + 1];
        if (v & 0x40) {
            coin |= 1u << (u + 4);
        }
        if (v & 0x80) {
            service |= 1u << (u + 4);
        }
    }

    int i;
    int prev;
    long cur;
    g_coinHistory[g_coinHistoryPos] = coin;
    if (++g_coinHistoryPos >= 8) {
        g_coinHistoryPos = 0;
    }
    cur = g_coinHistoryPos;
    {
        int t = cur - 1;
        prev = 7;
        if (t >= 0) {
            prev = t;
        }
    }
    cur -= 2;
    for (i = 0; i < 32; i++) {
        unsigned int mask = 1u << i;
        if (!(g_coinHistory[prev] & mask)) {
            int k = cur;
            int n = 7;
            int j;
            for (j = 0; j < 7; j++) {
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

    pressed = 0;
    if (g_acLibCoinInputDisabled == 0) {
        for (int channel = 0; channel < 32; channel++) {
            ReadCoinPulse(service, g_coinPulseTimers, channel, pressed);
        }
    }
    AmCoin_UpdateChute(id, b, a, pressed);
    return 0;
}

/* ---- acLib_tail.cpp ---- */
/* acLib media update, initialization and shared state. */
#include "game/acLib_private.h"

extern "C" {
MediaConfig g_mediaConfig;
unsigned int g_coinHistory[8];
unsigned int g_coinPulseTimers[32];
MediaRequestSlot g_mediaRequestSlot;
int g_acLibCoinInputDisabled;
int g_coinHistoryPos;
}

#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
static inline void CopyMediaRequest(struct MediaRequest *dst, const struct MediaRequest *src) {
    dst->state = src->state;
    dst->params = src->params;
    dst->len = src->len;
}
C_REGION_END
#pragma cplusplus reset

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
            if (g_mediaRequestSlot.req.state == 0) {
                MediaRequest *req = AmCoin_PopEvent();
                if (req == 0) {
                    goto done;
                }
                CopyMediaRequest(&g_mediaRequestSlot.req, req);
            }
            {
                MediaRequest *cur = &g_mediaRequestSlot.req;
                switch ((int)cur->state) {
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
        done:
            AmSys_SaveCoinBackup();
        }
        if (AmSys_IsStarted()) {
            acLibUpdateMedia();
        }
        AmSys_Update();
    }
    return 0;
}

extern "C" void AcLib_Shutdown(void) {
    AmSys_Shutdown();
}

extern "C" int AcLib_Init(int a, int b, int c) {
    int i;
    int boards;
    int ret;
    g_acLibCoinInputDisabled = 0;
    for (i = 0; i < 8; i++) {
        g_coinHistory[i] = 0;
        g_coinPulseTimers[i] = 0;
    }
    g_coinHistoryPos = 0;
    if (g_acLibVersion == 0) {
        return 1;
    }
    memset(&g_mediaConfig, 0, 0xC);
    g_mediaConfig.busy = a;
    ret = AmSys_Init(a, b, c);
    if (ret != 0) {
        return ret;
    }
    while (AmJvs_InitStep() == 5) {
        volatile int wait = 0x196E28;
        while (wait-- != 0) {
        }
    }
    boards = AmJvs_GetNodeCount();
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

extern "C" void AcLib_DisableCoinInput(void) {
    g_acLibCoinInputDisabled = 1;
}
