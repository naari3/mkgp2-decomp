#include <triforce/amjvs_internal.h>

s32 AmJvs_GetAnalogInfo(s32 node, u8* slots, u8* bits) {
    OSSemaphore* sem = &Mgr.sem;
    u8* count;
    JvsNode* nodes;
    s32 ret;

    OSWaitSemaphore(sem);
    count = Jvs_GetNodeCountPtr();
    nodes = Jvs_GetNodes();
    if (node < 1 || node > *count) {
        ret = 1;
    } else {
        if (slots != NULL) {
            *slots = nodes[node].analogCh;
        }
        if (bits != NULL) {
            *bits = nodes[node].analogBits;
        }
        ret = 0;
    }
    OSSignalSemaphore(sem);
    return ret;
}

s32 AmJvs_DecCoin(s32 node, u8 idx, s16 v) {
    OSSemaphore* sem = &Mgr.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = AmJvs_DecCoinNoLock(node, idx, v);
    OSSignalSemaphore(sem);
    return ret;
}
