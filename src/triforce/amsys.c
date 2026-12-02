/* Triforce system manager: brings up backup data, JVS, coin and the media
 * board, then runs the board link state machine once per frame. */
#include <dolphin.h>
#include <string.h>

typedef struct AmCoinSlot {
    /* 0x0 */ u32 credits;
    /* 0x4 */ u32 bonus;
    /* 0x8 */ u32 unk8;
    /* 0xC */ u16 total;
    /* 0xE */ u16 service;
} AmCoinSlot;

typedef struct AmNetCfg {
    /* 0x0 */ u8 type;
    /* 0x1 */ u8 a;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 c;
    /* 0x4 */ u8 d;
    /* 0x5 */ u8 e;
    /* 0x6 */ u8 pad[10];
} AmNetCfg;

typedef struct AmBackup {
    /* 0x000 */ u8 version;
    /* 0x001 */ u8 unk01[5];
    /* 0x006 */ u8 region[2];
    /* 0x008 */ u8 gameId[8];
    /* 0x010 */ u8 coinCfg[0x20];
    /* 0x030 */ AmCoinSlot slot[4];
    /* 0x070 */ u8 jvsCfg[0x40];
    /* 0x0B0 */ AmNetCfg netCfg;
    /* 0x0C0 */ u8 unkC0[0x134];
} AmBackup;

typedef struct AmInfo {
    /* 0x00 */ u8 region[2];
    /* 0x02 */ u8 jvsVer[2];
    /* 0x04 */ u8 jvsCmdVer[2];
    /* 0x06 */ u8 mbVer[2];
    /* 0x08 */ u8 gameId[8];
    /* 0x10 */ u8 commVer;
    /* 0x12 */ u16 boardId;
    /* 0x14 */ u8 netVer[2];
    /* 0x16 */ u8 unk16[2];
    /* 0x18 */ char serial[0x14];
    /* 0x2C */ char mbSerial[0x14];
    /* 0x40 */ u8 date[8];
    /* 0x48 */ char netSerial[0x14];
    /* 0x5C */ u8 unk5C[0x84];
} AmInfo;

typedef struct AmFirm {
    /* 0x0 */ u32 size;
    /* 0x4 */ void* buf;
} AmFirm;

typedef struct AmSys {
    /* 0x00 */ u32 ready;
    /* 0x04 */ s32 mode;
    /* 0x08 */ s32 dirty;
    /* 0x0C */ u32 state;
    /* 0x10 */ u8 mbId;
    /* 0x11 */ u8 netId;
    /* 0x12 */ u8 numCoin;
    /* 0x14 */ u32 ip;
    /* 0x18 */ s32 ownFirm;
    /* 0x1C */ AmFirm firm;
    /* 0x24 */ AmInfo info;
} AmSys;

typedef struct AmThread {
    /* 0x0000 */ OSThread thread;
    /* 0x0318 */ u8 stack[0x1000];
    /* 0x1318 */ OSMessageQueue queue;
    /* 0x1338 */ void* msgs[0x10];
} AmThread;

typedef struct AmOptions {
    /* 0x00 */ u8 coinA;
    /* 0x01 */ u8 coinB;
    /* 0x02 */ u8 numCoin;
    /* 0x04 */ u32 coinCfg;
    /* 0x08 */ s32 clearCoin;
    /* 0x0C */ u8 keep;
    /* 0x10 */ AmFirm firm;
} AmOptions;

typedef struct AmBackupDesc {
    char id[8];
    u32 size;
    u32 flags;
} AmBackupDesc;

extern s32 lbl_806CF010;

extern s32 exi_disconnect(s32 a0);
extern s32 exi_connect2(s32 a0, s32 a1);
extern s32 BackupWriteSlot0(s32 a, AmBackup* bk);
extern u32 fn_80288668(s32 a, AmBackup* bk);
extern void fn_80288B80(void);
extern s32 BackupInit(const AmBackupDesc* desc);
extern void AmCoin_GetStats(void* p);
extern void AmCoin_GetSlots(void* p);
extern void AmCoin_GetConfig(void* p);
extern s32 AmCoin_TakeDirty(s32 kind);
extern void AmCoin_Clear(void);
extern void AmCoin_Init(void* a, void* b, void* c);
extern void AmCoin_ApplyConfigBytes(void* p, u32 cfg);
extern void AmJvs_SetBaseOutput(void* p);
extern void AmJvs_Shutdown(void);
extern s32 AmJvs_Init(void);
extern void Net_SendChannel(u8 ch);
extern void Net_HandleIrq(u8 ch);
extern s32 Net_WaitIrq(u8* ch);
extern s32 NetChan_Free(u8 id);
extern void Net_SetCallback(u32 idx, void* cb);
extern void Net_SetSendHook(s32 (*cb)(u8));
extern void fn_8028D704(s32 (*cb)(u8));
extern void Net_SetBase(u32 idx, u32 val);
extern u8 fn_8028D870(void);
extern s32 fn_8028D8CC(u8 id, void* arg);
extern void fn_8028EAA8(u8 id);
extern u8 Net_AddDevice(u8 id);
extern u8 Net_DetectMediaBoard(void);
extern void Net_Shutdown(void);
extern s32 Net_Init(s32 a);
extern s32 fn_802908D0(char* out);
extern s32 fn_802909FC(char* out);
extern s32 fn_80290B28(u16* a, u16* b);
extern s32 fn_80290C6C(u16* a, u16* b);
extern s32 fn_80290DB0(u8 id, u32* out);
extern u8 fn_80290E44(s32 mask, u32 a0);
extern u8* Jvs_GetTxResultPtr(void);

extern AmThread g_amSendThread;
extern AmThread g_amIrqThread;
extern AmBackup amsys_bss_806A44A8;
extern AmSys amsys_bss_806A469C;

extern u32 amsys_bss_806D1E48;
extern u32 amsys_bss_806D1E4C;
extern u8 amsys_bss_806D1E50;
extern s32 amsys_bss_806D1E54;

static const AmBackupDesc BackupDesc = {"ACBU0001", 0x1F4, 0x83};
static const AmNetCfg DefaultNetCfg = {0x20, 0x0E, 0x1A, 0xFF, 0xFF, 0xFF};
static const char FirmPath[] = "firmware.asic";

#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

static inline void InsertDash(char* s) {
    s32 i;

    if (s[4] != '-') {
        for (i = 16; i > 4; i--) {
            s[i] = s[i - 1];
        }
        s[i] = '-';
    }
}

AmInfo* AmSys_GetInfo(void) {
    return &amsys_bss_806A469C.info;
}

BOOL fn_80293BCC(void) {
    return amsys_bss_806A469C.state >= 4;
}

u32 AmSys_IsReady(void) {
    return amsys_bss_806A469C.ready;
}

BOOL AmSys_ValidateNetCfg(AmNetCfg* cfg) {
    BOOL ok = TRUE;
    u32 max;

    if (cfg == NULL) {
        return FALSE;
    }
    switch (cfg->type) {
    case 0x20:
        if (cfg->a < 10 || cfg->a > 60) {
            cfg->a = CLAMP(cfg->a, 10, 60);
            ok = FALSE;
        }
        if (cfg->b < 10 || cfg->b > 60) {
            cfg->b = CLAMP(cfg->b, 10, 60);
            ok = FALSE;
        }
        if (cfg->c < 155 || cfg->c > 255) {
            cfg->c = CLAMP(cfg->c, 155, 255);
            ok = FALSE;
        }
        if (cfg->d < 155 || cfg->d > 255) {
            cfg->d = CLAMP(cfg->d, 155, 255);
            ok = FALSE;
        }
        if (cfg->e < 155 || cfg->e > 255) {
            cfg->e = CLAMP(cfg->e, 155, 255);
            ok = FALSE;
        }
        max = cfg->c;
        if (max < cfg->d) {
            max = cfg->d;
        }
        if (max < cfg->e) {
            max = cfg->e;
        }
        if (max * cfg->b > 0x2BD4) {
            ok = FALSE;
            cfg->b = 0x2BD4 / max;
        }
        break;
    default:
        *cfg = DefaultNetCfg;
        return FALSE;
    }
    return ok;
}

s32 AmSys_LoadFirmware(u8 id);

s32 fn_80293DD4(void) {
    AmSys* s = &amsys_bss_806A469C;
    AmFirm* firm;
    AmInfo* info;
    s32 i;
    u32 ip;
    u16 ver;
    u16 unused;

    switch (s->state) {
    case 0:
    case 4:
        break;
    case 1:
        amsys_bss_806A469C.mbId = Net_DetectMediaBoard();
        if (amsys_bss_806A469C.mbId == 0) {
            s->state = 0;
            break;
        }
        s->state = 2;
        AmSys_LoadFirmware(amsys_bss_806A469C.mbId);
    case 2:
        firm = &amsys_bss_806A469C.firm;
        if (fn_8028D8CC(amsys_bss_806A469C.mbId, &firm->size) != 0) {
            break;
        }
        amsys_bss_806A469C.numCoin = fn_8028D870();
        if (amsys_bss_806A469C.ownFirm != 0 && firm->size != 0 && firm->buf != NULL) {
            firm->size = 0;
            OSFreeToHeap(lbl_806CF010, firm->buf);
            firm->buf = NULL;
        }
        s->state = 3;
        amsys_bss_806D1E4C = 0;
        amsys_bss_806D1E48 = 0;
        amsys_bss_806D1E50 = 0;
    case 3:
        if (amsys_bss_806D1E4C == 0) {
            amsys_bss_806D1E50 = fn_80290E44(0, 1);
            if (amsys_bss_806D1E50 == 0) {
                s->state = 0;
                break;
            }
        }
        ip = 0;
        if (fn_80290DB0(amsys_bss_806D1E50, &ip) != 0) {
            if (++amsys_bss_806D1E4C < 60) {
                break;
            }
            if (++amsys_bss_806D1E48 >= 10) {
                s->state = 0;
            }
            amsys_bss_806D1E4C = 0;
            NetChan_Free(amsys_bss_806D1E50);
            amsys_bss_806D1E50 = 0;
            fn_8028EAA8(amsys_bss_806A469C.mbId);
            break;
        }
        amsys_bss_806D1E50 = 0;
        Net_SetBase(0, ip);
        info = &amsys_bss_806A469C.info;
        ver = 0;
        fn_80290C6C(&ver, NULL);
        info->mbVer[1] = ver;
        info->mbVer[0] = (ver >> 8) & 0xFF;
        fn_802909FC(info->mbSerial);
        if (info->mbSerial[4] != '-') {
            for (i = 16; i > 4; i--) {
                info->mbSerial[i] = info->mbSerial[i - 1];
            }
            info->mbSerial[i] = '-';
        }
        amsys_bss_806A469C.ip = ip;
        amsys_bss_806A469C.netId = Net_AddDevice(amsys_bss_806A469C.mbId);
        if (amsys_bss_806A469C.netId == 0) {
            s->state = 4;
            break;
        }
        s->state = 5;
    case 5:
        if (fn_8028D8CC(amsys_bss_806A469C.netId, NULL) != 0) {
            break;
        }
        s->state = 6;
        amsys_bss_806D1E4C = 0;
        amsys_bss_806D1E48 = 0;
        amsys_bss_806D1E50 = 0;
    case 6:
        if (amsys_bss_806D1E4C == 0) {
            amsys_bss_806D1E50 = fn_80290E44(0x80000000, 1);
            if (amsys_bss_806D1E50 == 0) {
                s->state = 0;
                break;
            }
        }
        ip = 0;
        if (fn_80290DB0(amsys_bss_806D1E50, &ip) != 0) {
            if (++amsys_bss_806D1E4C < 60) {
                break;
            }
            if (++amsys_bss_806D1E48 >= 10) {
                s->state = 4;
                amsys_bss_806A469C.netId = 0;
            }
            amsys_bss_806D1E4C = 0;
            NetChan_Free(amsys_bss_806D1E50);
            amsys_bss_806D1E50 = 0;
            fn_8028EAA8(amsys_bss_806A469C.netId);
            break;
        }
        amsys_bss_806D1E50 = 0;
        info = &amsys_bss_806A469C.info;
        unused = 0;
        fn_80290B28(&unused, NULL);
        info->netVer[1] = unused;
        info->netVer[0] = (unused >> 8) & 0xFF;
        fn_802908D0(info->netSerial);
        if (info->netSerial[4] != '-') {
            for (i = 16; i > 4; i--) {
                info->netSerial[i] = info->netSerial[i - 1];
            }
            info->netSerial[i] = '-';
        }
        s->state = 4;
        break;
    }
    return 0;
}

s32 AmSys_SaveCoinBackup(void) {
    s32 ret = 0;
    AmBackup* bk = &amsys_bss_806A44A8;
    s32 r;

    if (AmCoin_TakeDirty(1)) {
        AmCoin_GetSlots(bk->slot);
        amsys_bss_806A469C.dirty = 1;
    }
    if (AmCoin_TakeDirty(2)) {
        AmCoin_GetStats(bk->jvsCfg);
        amsys_bss_806A469C.dirty = 1;
    }
    if (amsys_bss_806A469C.dirty != 0) {
        r = BackupWriteSlot0(0, bk);
        if (r == 5) {
            ret = 6;
        } else if (r != 0) {
            ret = 1;
        }
        if (r != 5) {
            amsys_bss_806A469C.dirty = 0;
        }
    }
    return ret;
}

s32 AmSys_SendThread(OSMessageQueue* queue) {
    void* msg;

    while (OSReceiveMessage(queue, &msg, 1)) {
        Net_SendChannel((u8)(u32)msg);
    }
    return 0;
}

s32 AmSys_IrqThread(void) {
    u8 ch;

    while (Net_WaitIrq(&ch)) {
        Net_HandleIrq(ch);
    }
    return 0;
}

s32 AmSys_QueueSend(u8 ch) {
    OSSendMessage(&g_amSendThread.queue, (void*)(u32)ch, 1);
    return 0;
}

s32 fn_8029440C(u8 ch) {
    OSSendMessage(&g_amIrqThread.queue, (void*)(u32)ch, 1);
    return 0;
}

static inline void FillStack(AmThread* t) {
    s32 i;

    for (i = 0; i < 0x1000; i += 4) {
        t->stack[i + 0] = 'S';
        t->stack[i + 1] = 'E';
        t->stack[i + 2] = 'G';
        t->stack[i + 3] = 'A';
    }
}

void AmSys_StartNetThreads(void) {
    OSMessageQueue* irqQueue;
    OSMessageQueue* sendQueue;

    memset(&g_amIrqThread, 0, sizeof(AmThread));
    FillStack(&g_amIrqThread);
    memset(&g_amSendThread, 0, sizeof(AmThread));
    FillStack(&g_amSendThread);
    irqQueue = &g_amIrqThread.queue;
    OSInitMessageQueue(irqQueue, g_amIrqThread.msgs, 0x10);
    sendQueue = &g_amSendThread.queue;
    OSInitMessageQueue(sendQueue, g_amSendThread.msgs, 0x10);
    OSCreateThread(&g_amIrqThread.thread, (void* (*)(void*))AmSys_IrqThread, irqQueue, irqQueue, 0x1000, 8, 1);
    OSResumeThread(&g_amIrqThread.thread);
    OSCreateThread(&g_amSendThread.thread, (void* (*)(void*))AmSys_SendThread, sendQueue, sendQueue, 0x1000, 8, 1);
    OSResumeThread(&g_amSendThread.thread);
    fn_8028D704(fn_8029440C);
    Net_SetSendHook(AmSys_QueueSend);
}

s32 AmSys_LoadFirmware(u8 id) {
    DVDFileInfo fi;
    AmFirm firm;
    s32 entry;

    if (amsys_bss_806A469C.firm.size != 0 && amsys_bss_806A469C.firm.buf != NULL) {
        return 0;
    }
    switch (id) {
    case 0x29:
        entry = DVDConvertPathToEntrynum(FirmPath);
        if (entry < 0) {
            return 1;
        }
        DVDFastOpen(entry, &fi);
        memset(&firm, 0, sizeof(firm));
        firm.size = fi.length;
        firm.buf = OSAllocFromHeap(lbl_806CF010, fi.length);
        if (firm.buf == NULL) {
            DVDClose(&fi);
            return 1;
        }
        if (DVDReadPrio(&fi, firm.buf, firm.size, 0, 2) < firm.size) {
            OSFreeToHeap(lbl_806CF010, firm.buf);
            DVDClose(&fi);
            return 1;
        }
        DVDClose(&fi);
        amsys_bss_806A469C.firm = firm;
        amsys_bss_806A469C.ownFirm = 1;
        break;
    }
    return 0;
}

s32 AmSys_Shutdown(void) {
    AmJvs_Shutdown();
    Net_Shutdown();
    AmCoin_Clear();
    fn_80288B80();
    memset(&amsys_bss_806A469C, 0, sizeof(AmSys));
    return 0;
}

static inline void GetDate(u8* out) {
    OSCalendarTime t;

    if (out != NULL) {
        OSTicksToCalendarTime(OSGetTime(), &t);
        out[0] = CLAMP(t.year, 2000, 2099) - 2000;
        out[1] = CLAMP(t.mon, 0, 11) + 1;
        out[2] = CLAMP(t.mday, 1, 31);
        out[3] = CLAMP(t.hour, 0, 23);
        out[4] = CLAMP(t.min, 0, 59);
        out[5] = CLAMP(t.sec, 0, 59);
        out[6] = CLAMP(t.wday, 0, 6);
        out[7] = 0;
    }
}

s32 AmSys_Init(s32 mode, s32 netArg, AmOptions* optIn) {
    AmBackup* bk = &amsys_bss_806A44A8;
    AmOptions opt;
    AmInfo* info;
    s32 i;
    u32 r;

    amsys_bss_806D1E54 = 0;
    memset(&amsys_bss_806A469C, 0, sizeof(AmSys));
    amsys_bss_806A469C.ready = 0;
    amsys_bss_806A469C.mode = mode;
    amsys_bss_806A469C.dirty = 0;
    amsys_bss_806A469C.state = 1;
    amsys_bss_806A469C.mbId = 0;
    amsys_bss_806A469C.netId = 0;
    amsys_bss_806A469C.numCoin = 8;
    if (optIn != NULL) {
        memcpy(&opt, optIn, sizeof(AmOptions));
    } else {
        memset(&opt, 0, sizeof(AmOptions));
    }
    if (opt.firm.size != 0 && opt.firm.buf != NULL) {
        amsys_bss_806A469C.firm = opt.firm;
        amsys_bss_806A469C.ownFirm = 0;
    }
    if (BackupInit(&BackupDesc) != 0) {
        return 2;
    }
    r = fn_80288668(0, bk);
    if (r == 1) {
        memset(bk, 0, sizeof(AmBackup));
        bk->version = 1;
        bk->netCfg = DefaultNetCfg;
        amsys_bss_806A469C.dirty = 1;
    } else if (r != 0) {
        amsys_bss_806A469C.dirty = 1;
    }
    if (bk->version < 1) {
        bk->version = 1;
        amsys_bss_806A469C.dirty = 1;
    }
    if (opt.coinA != 0) {
        bk->coinCfg[0] = opt.coinA;
    }
    if (opt.coinB != 0) {
        bk->coinCfg[1] = opt.coinB;
    }
    if (opt.numCoin != 0) {
        bk->coinCfg[2] = opt.numCoin;
    }
    if (opt.coinCfg != 0) {
        AmCoin_ApplyConfigBytes(bk->coinCfg, opt.coinCfg);
    }
    if (opt.clearCoin != 0) {
        memset(bk->slot, 0, sizeof(bk->slot));
        amsys_bss_806A469C.dirty = 1;
    } else {
        for (i = 0; i < bk->coinCfg[2]; i++) {
            if (opt.keep & 1) {
                bk->slot[i].credits = 0;
                amsys_bss_806A469C.dirty = 1;
            }
            if (~opt.keep & 2) {
                bk->slot[i].bonus = 0;
                amsys_bss_806A469C.dirty = 1;
            }
            if (~opt.keep & 4) {
                bk->slot[i].total = 0;
                amsys_bss_806A469C.dirty = 1;
            }
            if (~opt.keep & 8) {
                bk->slot[i].service = 0;
                amsys_bss_806A469C.dirty = 1;
            }
        }
    }
    AmCoin_Init(bk->coinCfg, bk->slot, bk->jvsCfg);
    if (AmCoin_TakeDirty(0)) {
        AmCoin_GetConfig(bk->coinCfg);
        amsys_bss_806A469C.dirty = 1;
    }
    if (AmCoin_TakeDirty(1)) {
        AmCoin_GetSlots(bk->slot);
        amsys_bss_806A469C.dirty = 1;
    }
    if (AmCoin_TakeDirty(2)) {
        AmCoin_GetStats(bk->jvsCfg);
        amsys_bss_806A469C.dirty = 1;
    }
    if (!AmSys_ValidateNetCfg(&bk->netCfg)) {
        amsys_bss_806A469C.dirty = 1;
    }
    if (amsys_bss_806A469C.dirty != 0) {
        BackupWriteSlot0(0, bk);
        amsys_bss_806A469C.dirty = 0;
    }
    if (Net_Init(netArg) != 0) {
        return 3;
    }
    Net_SetCallback(0, bk->jvsCfg);
    info = &amsys_bss_806A469C.info;
    Net_SetCallback(1, info);
    AmSys_StartNetThreads();
    if (AmJvs_Init() != 0) {
        return 4;
    }
    AmJvs_SetBaseOutput(&bk->netCfg);
    amsys_bss_806A469C.ready = 1;
    memcpy(info->region, bk->region, 2);
    memcpy(info->jvsVer, Jvs_GetTxResultPtr() + 0x20, 2);
    memcpy(info->jvsCmdVer, Jvs_GetTxResultPtr() + 0x22, 2);
    memcpy(info->gameId, bk->gameId, 8);
    info->commVer = Jvs_GetTxResultPtr()[0x28];
    info->boardId = *(u16*)(Jvs_GetTxResultPtr() + 0x2A);
    memcpy(info->serial, Jvs_GetTxResultPtr() + 6, 0x10);
    if (info->serial[4] != '-') {
        for (i = 16; i > 4; i--) {
            info->serial[i] = info->serial[i - 1];
        }
        info->serial[i] = '-';
    }
    GetDate(info->date);
    return 0;
}

s32 AmSys_ExiRelease(s32 a0) {
    if (--amsys_bss_806D1E54 == 0) {
        return exi_disconnect(a0);
    }
    return 1;
}

s32 AmSys_ExiAcquire(s32 a0, s32 a1) {
    if (amsys_bss_806D1E54++ == 0) {
        return exi_connect2(a0, a1);
    }
    return 1;
}

/* CW allocates these deferred zero-initialized definitions in reverse order. */
s32 amsys_bss_806D1E54;
u8 amsys_bss_806D1E50;
u32 amsys_bss_806D1E4C;
u32 amsys_bss_806D1E48;
AmSys amsys_bss_806A469C;
AmBackup amsys_bss_806A44A8;
AmThread g_amIrqThread;
AmThread g_amSendThread;
