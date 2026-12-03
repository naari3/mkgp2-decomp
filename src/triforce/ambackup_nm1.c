#include <triforce/ambackup_private.h>

u8 g_amBackupBuffer[0xD800];
BackupState g_amBackupState;
const BackupInfo g_amBackupInfo[1] = {{0x2000, 0x20}};

/* Running-sum checksum: the sum is a parameter so it takes r4 between the
 * pointer (r3) and the count (r5), as in the target. */
static inline u16 ChecksumFrom(u8* p, u16 sum, u32 n) {
    while (n != 0) {
        sum += *p++;
        n--;
    }
    return sum;
}
/* Needs GC/1.3 with common-subexpression elimination off, and hdr declared
 * before size, for the target register order. */
s32 BackupWriteRecord(u32 chan, void* data, BackupEntry* e) {
    const BackupInfo* info;
    BackupHeader* hdr;
    u32 size;
    u32 recSize;
    u32 total;

    if (chan > 1 || data == NULL || e == NULL) {
        return 1;
    }
    if (e->cfg.id[0] == 0) {
        return 1;
    }
    info = &g_amBackupInfo[chan];
    size = (e->cfg.size + 3) & ~3;
    hdr = (BackupHeader*)g_amBackupBuffer;
    recSize = (size + 0xC + info->align - 1) & -info->align;
    total = (e->cfg.flags & 2) ? recSize * 2 : recSize;
    if (e->reset && e->addr != 0) {
        total = info->words * 4 - e->addr;
        e->reset = FALSE;
    }
    memset(g_amBackupBuffer, 0, recSize);
    memcpy(hdr->data, data, e->cfg.size);
    memcpy(hdr->id, e->cfg.id, 8);
    hdr->words = size >> 2;
    if (e->cfg.flags & 1) {
        hdr->sum = ChecksumFrom(hdr->data, 0, e->cfg.size);
    } else {
        hdr->sum = 0;
    }
    if (e->cfg.flags & 2) {
        memcpy(g_amBackupBuffer + recSize, g_amBackupBuffer, recSize);
    }
    if (BackupWriteBytes(chan, (e->cfg.flags >> 4) & 1, g_amBackupBuffer, e->addr, total)) {
        return 1;
    }
    return 0;
}
