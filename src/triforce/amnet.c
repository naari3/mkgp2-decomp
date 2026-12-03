#include <triforce/amnet_priv.h>

s32 Net_SendChannel(u8 ch) {
    OSSemaphore* sem = &g_amNet.sem;
    s32 ret;

    OSWaitSemaphore(sem);
    ret = Net_SendChannelImpl(ch);
    OSSignalSemaphore(sem);
    return ret;
}
