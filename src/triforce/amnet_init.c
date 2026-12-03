#include <triforce/amnet_priv.h>

u8 Net_AddDevice(u8 id) {
    switch (id) {
    default:
    case 0x21:
        return 0;
    case 0x29:
        if (FindDev(0xA9) == NULL && g_amNet.numDev < 2) {
            g_amNet.dev[g_amNet.numDev++].id = 0xA9;
            return 0xA9;
        }
        return 0;
    }
}

u8 Net_DetectMediaBoard(void) {
    DVDCommandBlock block;
    const u8* p;
    u32 v;
    u8 id;

    memset(&block, 0, sizeof(block));
    v = DVDCmd65Sync(&block);
    id = BSWAP32(v);
    for (p = lbl_806DC930; *p != 0;) {
        if (*p++ == id) {
            if (FindDev(id) == NULL && g_amNet.numDev < 2) {
                g_amNet.dev[g_amNet.numDev++].id = id;
                return id;
            }
            return 0;
        }
    }
    return 0;
}

s32 Net_Shutdown(void) {
    u16 v;

    AmExi_ReadIrqMask(0, 2, &v);
    v |= 0x37F;
    AmExi_WriteIrqMask(0, 2, v);
    if (!AmSys_ExiRelease(0)) {
        return 1;
    }
    memset(&g_amNet, 0, sizeof(NetState));
    return 0;
}

s32 Net_Init(u32 param) {
    u16 v;

    memset(&g_amNet, 0, sizeof(NetState));
    g_amNet.param = param;
    g_amNet.unkC8 = 0x01000000;
    OSInitSemaphore(&g_amNet.sem, 1);
    memset(g_amNetChans, 0, sizeof(g_amNetChans));
    if (!AmSys_ExiAcquire(0, 2)) {
        return 1;
    }
    OSInitSemaphore(&g_amNet.irqSem, 0);
    if (g_amNetIrqHandlers[4] != NULL) {
        g_amNetIrqHandlers[4]();
    }
    AmExi_SetExiCallback(2, (EXICallback)Net_OnExiIrq);
    AmExi_ReadIrqMask(0, 2, &v);
    v &= ~0x7E;
    AmExi_WriteIrqMask(0, 2, v);
    return 0;
}

void Net_AckIrqKind4(void) {
    AmExi_WriteControl(0, 2, 0x201);
    AmExi_AckIrq(0, 2, 0x14);
}

void Net_AfterSendKind3(void) {
    u8 info[0x20];
    u8 raw[0x40];
    void* buf = ALIGN32(raw);

    DevRead(0x88000000, buf, 0x20);
    memcpy(info, buf, 0x20);
}

void Net_AckIrqKind3(void) {
    AmExi_AckIrq(0, 2, 0x10);
}

void Net_AfterSendKind2(void) {
    DevPoke(0x84000040, 0x01000000);
}

void Net_AckIrqKind2(void) {
    AmExi_AckIrq(0, 2, 4);
}

void Net_AfterSendKind1(void) {
    AmExi_WriteControl(0, 2, 0);
}

void Net_AckIrqKind1(void) {
    AmExi_WriteControl(0, 2, 0x201);
}
