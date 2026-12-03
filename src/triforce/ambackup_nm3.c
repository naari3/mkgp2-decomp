#include <triforce/ambackup_private.h>

s32 BackupInit(BackupConfig* cfg) {
    BackupEntry* e;
    const BackupInfo* info;
    u32 alignment;
    u32 chan;

    memset(&g_amBackupState, 0, 0x3C);
    OSInitSemaphore(&g_amBackupState.sem, 1);
    if (!AmSys_ExiAcquire(0, 2)) {
        return 1;
    }
    if (cfg == NULL) {
        for (chan = 0; chan < 1; chan++) {
            if (BackupLoadHeader(chan)) {
                return 1;
            }
        }
    } else {
        for (chan = 0; chan < 1; chan++) {
            e = &g_amBackupState.entry[chan][0];
            info = &g_amBackupInfo[chan];
            e->addr = 0;
            e->cfg = *cfg;
            alignment = info->align;
            e[1].addr = (e->cfg.size + 0xC + alignment - 1) & -alignment;
            if (e->cfg.flags & 2) {
                e[1].addr *= 2;
            }
        }
    }
    return 0;
}
