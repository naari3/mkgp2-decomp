#include <triforce/ambackup_private.h>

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


s32 BackupWriteSlot1(u32 chan, void* data) {
    s32 ret;
    OSSemaphore* sem;

    if (chan > 1 || data == NULL) {
        return 1;
    }
    sem = &ambackup_nm1_bss_80690DE0.sem;
    if (OSTryWaitSemaphore(sem) <= 0) {
        return 5;
    }
    ret = BackupWriteRecord(chan, data, &ambackup_nm1_bss_80690DE0.entry[chan][1]);
    OSSignalSemaphore(sem);
    return ret;
}

s32 BackupWriteSlot0(u32 chan, void* data) {
    s32 ret;
    OSSemaphore* sem;

    if (chan > 1 || data == NULL) {
        return 1;
    }
    sem = &ambackup_nm1_bss_80690DE0.sem;
    if (OSTryWaitSemaphore(sem) <= 0) {
        return 5;
    }
    ret = BackupWriteRecord(chan, data, &ambackup_nm1_bss_80690DE0.entry[chan][0]);
    OSSignalSemaphore(sem);
    return ret;
}
