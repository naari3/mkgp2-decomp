#include <triforce/amjvs_internal.h>

u32 amjvs_nm7_bss_806D1E3C;
u32 amjvs_nm7_bss_806D1E38;

#define NEXT_STATE()  \
    Mgr.state++;      \
    InitTimer = 0;    \
    InitNode = 0

static const char lbl_803F2768[] = "namco ltd.;GC-AM BASE PCB;Ver1.00;JPN,TRIFORCE";

s32 fn_8028BAD0(void) {
    u8* res = Jvs_GetTxResultPtr();
    u8* count = Jvs_GetNodeCountPtr();
    JvsNode* nodes = Jvs_GetNodes();
    OSSemaphore* sem;
    JvsFeatures* n;
    u32 bits;

    if (Mgr.ready) {
        return 0;
    }
    sem = &Mgr.sem;
    OSWaitSemaphore(sem);
    switch (Mgr.state) {
    case 0:
        fn_802856A4(AmJvs_DispatchVendorReply);
        NEXT_STATE();
        break;
    case 1:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsReq_Begin(0);
        JvsReq_Reset();
        fn_802854B0();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 2) {
            NEXT_STATE();
        }
        break;
    case 2:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 60) {
            NEXT_STATE();
        }
        break;
    case 3:
        InitTimer++;
        if (!(res[0x17] & 1)) {
            JvsTx_Begin();
            BaseReq_GetStatus();
            JvsTx_Finish();
            JvsTx_Send();
            break;
        }
        Mgr.state++;
        InitTimer = 0;
        InitNode = 0;
    case 4:
        if (InitTimer++ == 0 && InitNode == 0) {
            InitNode = 1;
        }
        if (InitNode < 16 && (res[0x17] & 1) && *count == InitNode - 1) {
            JvsTx_Begin();
            JvsReq_Begin(0);
            JvsReq_SetAddress(InitNode);
            fn_802854B0();
            JvsTx_Finish();
            JvsTx_Send();
            InitTimer = 0;
            Mgr.state++;
            break;
        }
        Mgr.state = 6;
        InitTimer = 0;
        InitNode = 0;
        break;
    case 5:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 3) {
            Mgr.state = 4;
            InitTimer = 0;
            InitNode++;
        }
        break;
    case 6:
        if (InitTimer++ == 0 && InitNode == 0) {
            InitNode = 1;
        }
        if (InitNode <= *count && InitNode < 16) {
            JvsTx_Begin();
            JvsReq_Begin(InitNode);
            JvsReq_IoIdent();
            fn_802854B0();
            JvsTx_Finish();
            JvsTx_Send();
            InitTimer = 0;
            Mgr.state++;
            break;
        }
        Mgr.state = 10;
        InitTimer = 0;
        InitNode = 0;
        break;
    case 7:
        JvsTx_Begin();
        JvsReq_Begin(InitNode);
        JvsReq_CmdRevision();
        JvsReq_JvsRevision();
        JvsReq_CommVersion();
        JvsReq_FeatureCheck();
        fn_802854B0();
        JvsTx_Finish();
        JvsTx_Send();
        InitTimer = 0;
        Mgr.state++;
        break;
    case 8:
        JvsTx_Begin();
        JvsReq_Begin(InitNode);
        JvsReq_MainBoardId(lbl_803F2768);
        fn_802854B0();
        JvsTx_Finish();
        JvsTx_Send();
        InitTimer = 0;
        Mgr.state++;
        break;
    case 9:
        bits = 0;
        n = (JvsFeatures*)&nodes[InitNode].players;
        if (n->players != 0) {
            bits |= 1;
        }
        if (n->coinSlots != 0) {
            bits |= 2;
        }
        if (n->analogCh != 0) {
            bits |= 4;
        }
        if (n->rotary != 0) {
            bits |= 8;
        }
        if (n->keycode != 0) {
            bits |= 0x10;
        }
        if (n->screenPos != 0) {
            bits |= 0x20;
        }
        if (n->miscSw != 0) {
            bits |= 0x40;
        }
        if (n->hopperCh != 0) {
            bits |= 0x4000;
        }
        Mgr.node[InitNode].flags = bits;
        InitTimer = 0;
        Mgr.state = 6;
        InitNode++;
        break;
    case 10:
        InitTimer++;
        JvsTx_Begin();
        BaseReq_GetStatus();
        JvsTx_Finish();
        JvsTx_Send();
        if (InitTimer >= 2) {
            NEXT_STATE();
            OSSignalSemaphore(sem);
            AmJvs_UpdateErrorStats(TRUE);
            OSWaitSemaphore(sem);
            Mgr.ready = TRUE;
        }
        break;
    }
    OSSignalSemaphore(sem);
    return Mgr.ready ? 0 : 5;
}
