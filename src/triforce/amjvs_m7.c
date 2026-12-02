#include <triforce/amjvs_internal.h>

s32 AmJvs_Update(void) {
    u8* count = Jvs_GetNodeCountPtr();
    OSSemaphore* sem;
    JvsMgr* mgr;
    s32 i;
    s32 ret;

    JvsTx_Begin();
    BaseReq_GetStatus();
    for (i = 1; i <= *count; i++) {
        AmJvs_QueueNodeRequests(i);
    }
    sem = &Mgr.sem;
    OSWaitSemaphore(sem);
    mgr = &Mgr;
    if (mgr->outPending) {
        mgr->outPending = FALSE;
        if (mgr->out.data[0] == 0x20) {
            BaseReq_SetOutputReg(1, mgr->out.data[1] & 0x3F);
            BaseReq_SetOutputReg(0, mgr->out.data[2]);
            BaseReq_SetOutputReg(7, mgr->out.data[3]);
            BaseReq_SetOutputReg(8, mgr->out.data[4]);
            BaseReq_SetOutputReg(9, mgr->out.data[5]);
        }
    }
    if (Mgr.resetPending) {
        Mgr.resetPending = FALSE;
        BaseReq_GetAnalog();
    }
    OSSignalSemaphore(sem);
    ret = AmUart_Update();
    JvsTx_Finish();
    Jvs_GetTxState();
    JvsTx_Send();
    AmJvs_UpdateErrorStats(FALSE);
    return ret == 0 ? 0 : ret;
}
