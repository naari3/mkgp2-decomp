/* acLib reset handling. */
#include "game/acLib_private.h"

extern "C" int acLibUpdateMedia(void) {
    ResetState *rs = Net_GetResetState();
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
        if (acLib_tail_bss_80679E28.onReset != 0 && acLib_tail_bss_80679E28.onReset(error) == 0) {
            return 0;
        }
        sprintf(msg, lbl_803F13E4, rs->error);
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
