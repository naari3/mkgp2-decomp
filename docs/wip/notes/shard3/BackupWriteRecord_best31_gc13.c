#include <triforce/ambackup_private.h>

u8 g_amBackupBuffer[0xD800];
BackupState g_amBackupState;
const BackupInfo g_amBackupInfo[1] = {{0x2000, 0x20}};

s32 BackupWriteRecord(u32 chan, void* data, BackupEntry* e) {
    u32 size;
    BackupHeader* hdr;
    u32 recSize;
    const BackupInfo* info;
    u32 total;

    if (chan > 1 || NULL == data || e == NULL) {
        return 1;
    }
    if (e->cfg.id[0] == 0) {
        return 1;
    }
    hdr = (BackupHeader*)g_amBackupBuffer;
    { info = &g_amBackupInfo[chan]; }
    { size = (3 + e->cfg.size) & ~3; }
    recSize = (size + 0xC + info->align - 1) & -info->align;
    { total = (e->cfg.flags & 2) ? 2 * recSize : recSize; }
    if (e->reset && 0 != e->addr) {
        { total = info->words * 4 - e->addr; }
        e->reset = FALSE;
    }
    { memset(g_amBackupBuffer, 0, recSize); }
    { memcpy(hdr->data, data, e->cfg.size); }
    memcpy(hdr->id, e->cfg.id, 8);
    { hdr->words = size >> 2; }
    if (e->cfg.flags & 1) {
        char _t375 = e->cfg.size;
        hdr->sum = Checksum(hdr->data, _t375);
    } else {
        hdr->sum = 0;
    }
    if (2 & e->cfg.flags) {
        memcpy(recSize + g_amBackupBuffer, g_amBackupBuffer, recSize);
    }
    if (BackupWriteBytes(chan, (e->cfg.flags >> 4) & 1, g_amBackupBuffer, e->addr, total)) {
        return 1;
    }
    return 0;
}
