#include <triforce/ambackup_private.h>

s32 fn_80288B80(void) {
    if (!AmSys_ExiRelease(0)) {
        return 1;
    }
    memset(&g_amBackupState, 0, 0x3C);
    return 0;
}
