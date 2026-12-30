/* Triforce baseboard backup memory: each record is kept twice with a header
 * (id, size, checksum); reads take the copy that checks out. */
#include <triforce/ambackup_private.h>
#include "triforce/ambackup.h"

/* Writes len bytes of backup memory at addr: by DMA in mode 1, otherwise a
 * register write a byte. Only channel 0 exists. 1 on an error. */
s32 BackupWriteBytes(s32 chan, u32 mode, u8* bufIn, u32 addrIn, u32 lenIn) {
    u8* buf = bufIn;
    u32 len = lenIn;
    u32 addr = addrIn;
    switch (chan) {
    case 0:
        switch (mode) {
        case 1:
            AmExi_WaitIdle(0);
            if (!AmExi_WriteBlock(0, 2, addr, buf, len, FALSE)) {
                return 1;
            }
            AmExi_WaitIdle(0);
            break;
        case 0:
        default:
            while (len-- != 0) {
                if (!AmExi_WriteReg(0, 2, addr++, *buf++)) {
                    return 1;
                }
            }
            break;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Reads len bytes of backup memory at addr; mode as BackupWriteBytes. */
s32 BackupReadBytes(s32 chan, u32 mode, u32 addr, u8* bufIn, u32 lenIn) {
    u8* buf = bufIn;
    u32 len = lenIn;
    switch (chan) {
    case 0:
        switch (mode) {
        case 1:
            AmExi_WaitIdle(0);
            if (!AmExi_ReadBlock(0, 2, addr, buf, len, FALSE)) {
                return 1;
            }
            AmExi_WaitIdle(0);
            break;
        case 0:
        default:
            while (len-- != 0) {
                if (!AmExi_ReadReg(0, 2, addr++, buf++)) {
                    return 1;
                }
            }
            break;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Saves the second record (the game's, Backup.cpp). AMBACKUP_BUSY if the backup is busy. */
s32 BackupWriteSlot1(u32 chan, void* data) {
    s32 ret;
    OSSemaphore* sem;

    if (chan > 1 || data == NULL) {
        return 1;
    }
    sem = &g_amBackupState.sem;
    if (OSTryWaitSemaphore(sem) <= 0) {
        return AMBACKUP_BUSY;
    }
    ret = BackupWriteRecord(chan, data, &g_amBackupState.entry[chan][1]);
    OSSignalSemaphore(sem);
    return ret;
}

/* Saves the first record (the AM system's, AmSys). */
s32 BackupWriteSlot0(u32 chan, void* data) {
    s32 ret;
    OSSemaphore* sem;

    if (chan > 1 || data == NULL) {
        return 1;
    }
    sem = &g_amBackupState.sem;
    if (OSTryWaitSemaphore(sem) <= 0) {
        return AMBACKUP_BUSY;
    }
    ret = BackupWriteRecord(chan, data, &g_amBackupState.entry[chan][0]);
    OSSignalSemaphore(sem);
    return ret;
}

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
/* Writes a record (header, data, and the second copy if it has one) from
 * g_amBackupBuffer. After a failed read the rest of the memory after the
 * record is written over too.
 * Needs GC/1.3 with common-subexpression elimination off, and hdr declared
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
    total = (e->cfg.flags & BACKUP_TWO_COPIES) ? recSize * 2 : recSize;
    if (e->reset && e->addr != 0) {
        total = info->words * 4 - e->addr;
        e->reset = FALSE;
    }
    memset(g_amBackupBuffer, 0, recSize);
    memcpy(hdr->data, data, e->cfg.size);
    memcpy(hdr->id, e->cfg.id, 8);
    hdr->words = size >> 2;
    if (e->cfg.flags & BACKUP_CHECKSUM) {
        hdr->sum = ChecksumFrom(hdr->data, 0, e->cfg.size);
    } else {
        hdr->sum = 0;
    }
    if (e->cfg.flags & BACKUP_TWO_COPIES) {
        memcpy(g_amBackupBuffer + recSize, g_amBackupBuffer, recSize);
    }
    if (BackupWriteBytes(chan, (e->cfg.flags >> 4) & 1 /* BACKUP_BLOCK_MODE */, g_amBackupBuffer, e->addr, total)) {
        return 1;
    }
    return 0;
}

/* Reads the second record with the caller's layout cfg. A record that does
 * not check out (1) is written over in full by the next save. */
s32 BackupReadConfigured(u32 chan, void* data, BackupConfig* cfg) {
    s32 ret;
    OSSemaphore* sem;
    BackupEntry* e;

    if (chan > 1 || data == NULL || cfg == NULL) {
        return 1;
    }
    sem = &g_amBackupState.sem;
    if (OSTryWaitSemaphore(sem) <= 0) {
        return AMBACKUP_BUSY;
    }
    e = &g_amBackupState.entry[chan][1];
    e->cfg = *cfg;
    ret = BackupReadRecord(chan, data, e);
    e->reset = (ret == 1);
    OSSignalSemaphore(sem);
    return ret;
}

/* Reads the first record. */
s32 BackupRead(u32 chan, void* data) {
    s32 ret;
    OSSemaphore* sem;

    if (chan > 1 || data == NULL) {
        return 1;
    }
    sem = &g_amBackupState.sem;
    if (OSTryWaitSemaphore(sem) <= 0) {
        return AMBACKUP_BUSY;
    }
    ret = BackupReadRecord(chan, data, &g_amBackupState.entry[chan][0]);
    OSSignalSemaphore(sem);
    return ret;
}

/* Reads a record and copies out the first copy that checks out (id, size,
 * checksum). With two copies: 0 both good, 3 only the first, 2 only the
 * second, 1 neither; with one: 0 good, 1 bad. */
s32 BackupReadRecord(u32 chan, void* data, BackupEntry* e) {
    u8* buffer;
    BOOL* valid;
    u32 off;
    u32 words;
    BackupHeader* hdr;
    u32 i;
    u32 size;
    u32 recSize;
    u32 mode;
    const BackupInfo* info;
    BOOL ok[2];
    s32 k;
    s32 j;
    s32 result;

    if (chan > 1 || data == NULL || e == NULL) {
        return 1;
    }
    size = (e->cfg.size + 3) & ~3;
    info = g_amBackupInfo;
    info += chan;
    mode = (e->cfg.flags >> 4) & 1 /* BACKUP_BLOCK_MODE */;
    recSize = (size + 0xC + info->align - 1) & -info->align;
    if (BackupReadBytes(chan, mode, e->addr, g_amBackupBuffer,
                      (e->cfg.flags & BACKUP_TWO_COPIES) ? recSize * 2 : recSize)) {
        return 1;
    }
    ok[0] = TRUE;
    ok[1] = e->cfg.flags & BACKUP_TWO_COPIES;
    valid = ok;
    words = size >> 2;
    buffer = g_amBackupBuffer;
    for (i = 0, off = 0; i < 2; i++, off += recSize, valid++) {
        if (!*valid) {
            break;
        }
        hdr = (BackupHeader*)(buffer + off);
        if (e->cfg.id[0] != 0 && memcmp(hdr, e->cfg.id, 8) != 0) {
            *valid = FALSE;
        }
        if (hdr->words != words) {
            *valid = FALSE;
        }
        if (e->cfg.flags & BACKUP_CHECKSUM) {
            u16 sum;
            sum = ChecksumFrom(hdr->data, 0, e->cfg.size);
            if (sum != hdr->sum) {
                *valid = FALSE;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        k = j;
        if (e->cfg.flags & BACKUP_PREFER_SECOND) {
            k = 1 - j;
        }
        if (ok[k]) {
            memcpy(data, g_amBackupBuffer + k * recSize + 0xC, e->cfg.size);
            break;
        }
    }
    if (e->cfg.flags & BACKUP_TWO_COPIES) {
        if (ok[0]) {
            result = 3;
            if (ok[1]) { result = 0; }
            return result;
        }
        result = 1;
        if (ok[1]) { result = 2; }
        return result;
    }
    return !ok[0];
}

/* Takes the first record's layout from what is already in backup memory
 * (BackupInit without a layout; this game always passes one). Its check
 * can never fail: the "hdr == NULL" makes the whole test false. */
s32 BackupLoadHeader(u32 chan) {
    const BackupInfo* info;
    BackupHeader* hdr;
    BackupEntry* e;
    BackupEntry* mirror;
    u32 recSize;
    u16 sum;

    if (chan > 1) {
        return 1;
    }
    info = &g_amBackupInfo[chan];
    if (BackupReadBytes(chan, 0, 0, g_amBackupBuffer, info->words * 4)) {
        return 1;
    }
    hdr = (BackupHeader*)g_amBackupBuffer;
    recSize = (hdr->words + 0xC + info->align - 1) & -info->align;
    sum = ChecksumFrom(hdr->data, 0, hdr->words - 0xC);
    if ((recSize > info->words >> 1 || hdr->sum != sum) &&
        hdr == NULL) {
        return 1;
    }
    e = &g_amBackupState.entry[chan][0];
    e->addr = 0;
    e->cfg.flags = 0x83;
    mirror = e + 1;
    memcpy(e->cfg.id, hdr->id, 8);
    e->cfg.size = hdr->words * 4;
    mirror->addr = (e->cfg.size + info->align - 1) & -info->align;
    if (e->cfg.flags & BACKUP_TWO_COPIES) {
        mirror->addr <<= 1;
    }
    return 0;
}

/* Releases the EXI access and forgets the records. */
s32 AmBackup_Shutdown(void) {
    if (!AmSys_ExiRelease(0)) {
        return 1;
    }
    memset(&g_amBackupState, 0, 0x3C);
    return 0;
}

/* Sets up the first record with layout cfg (or reads it from the memory) and
 * puts the second record right after it. */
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
            if (e->cfg.flags & BACKUP_TWO_COPIES) {
                e[1].addr <<= 1;
            }
        }
    }
    return 0;
}

