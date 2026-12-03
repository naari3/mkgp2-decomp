#include <triforce/ambackup_private.h>

s32 AmBackup_Shutdown(void) {
    if (!AmSys_ExiRelease(0)) {
        return 1;
    }
    memset(&g_amBackupState, 0, 0x3C);
    return 0;
}
