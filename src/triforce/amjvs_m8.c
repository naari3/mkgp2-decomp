#include <triforce/amjvs_internal.h>

s32 AmJvs_Shutdown(void) {
    AmUart_CloseAll();
    return 0;
}

static inline void Delay(void) {
    volatile s32 n = 0x196E28;

    while (n-- != 0) {
    }
}

s32 AmJvs_Init(void) {
    u8* res;

    memset(&Mgr, 0, 0x26EC);
    OSInitSemaphore(&Mgr.sem, 1);
    JvsIo_Init();
    res = Jvs_GetTxResultPtr();
    if (res[0] != 0) {
        return 2;
    }
    if (res[3] != 0x10) {
        return 3;
    }
    switch (res[4] >> 4) {
    case 2:
        return 3;
    default:
        return 3;
    case 1:
        do {
            JvsTx_Begin();
            BaseReq_GetStatus();
            BaseReq_GetFirmVersion();
            BaseReq_GetCmdVersion();
            BaseReq_GetSerial();
            BaseReq_GetBoardInfo(0x3000);
            JvsTx_Finish();
            JvsTx_Send();
            Delay();
        } while (res[0] != 0);
        JvsTx_Begin();
        BaseReq_SetDefaultOutputs();
        fn_80282C68(1);
        JvsTx_Finish();
        JvsTx_Send();
        Delay();
        do {
            JvsTx_Begin();
            BaseReq_GetStatus();
            JvsTx_Finish();
            JvsTx_Send();
            Delay();
        } while (!(res[0x17] & 0x10));
        AmUart_Init();
        return 0;
    }
}
