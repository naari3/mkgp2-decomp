/* acLib media update, initialization and shared state. */
#include "game/acLib_private.h"

extern "C" {
MediaConfig acLib_tail_bss_80679E28;
unsigned int acLib_nm1_bss_80679E34[8];
unsigned int acLib_nm1_bss_80679E54[32];
MediaRequestSlot acLib_tail_bss_80679ED4;
int g_acLibCoinInputDisabled;
int acLib_tail_bss_806D1AD4;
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
        if (acLib_tail_bss_80679E28.busy == 0) {
            int boards = AmJvs_GetNodeCount();
            if (boards) {
                AcLib_PollBoardCoins(boards, 1);
                int second = boards - 1;
                if (second > 0) {
                    AcLib_PollBoardCoins((unsigned char)second, 2);
                }
            }
            if (acLib_tail_bss_80679ED4.req.state == 0) {
                MediaRequest *req = AmCoin_PopEvent();
                if (req == 0) {
                    goto done;
                }
                CopyMediaRequest(&acLib_tail_bss_80679ED4.req, req);
            }
            {
                MediaRequest *cur = &acLib_tail_bss_80679ED4.req;
                switch ((int)cur->state) {
                case 1: {
                    int port;
                    if (cur->params.port == 2) {
                        port = acLib_tail_bss_80679E28.port1;
                    } else {
                        port = acLib_tail_bss_80679E28.port0;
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
        acLib_nm1_bss_80679E34[i] = 0;
        acLib_nm1_bss_80679E54[i] = 0;
    }
    acLib_tail_bss_806D1AD4 = 0;
    if (acLib_tail_data_806D0A90 == 0) {
        return 1;
    }
    memset(&acLib_tail_bss_80679E28, 0, 0xC);
    acLib_tail_bss_80679E28.busy = a;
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
        acLib_tail_bss_80679E28.port0 = boards;
        break;
    case 0:
        break;
    case 2:
    default:
        AmCoin_SetChuteModes(0x10, 0x11);
        acLib_tail_bss_80679E28.port0 = boards;
        acLib_tail_bss_80679E28.port1 = boards - 1;
        break;
    }
    return 0;
}

extern "C" void AcLib_DisableCoinInput(void) {
    g_acLibCoinInputDisabled = 1;
}
