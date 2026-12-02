#include <triforce/amjvs_internal.h>

s32 AmJvs_GetCoins(s32 node, s16** out, u8* count) {
    OSSemaphore* sem = &Mgr.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = AmJvs_GetCoinsNoLock(node, out, count);
    OSSignalSemaphore(sem);
    return ret;
}
