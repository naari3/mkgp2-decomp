/* Triforce system manager: brings up backup data, JVS, coin and the media
 * board, then runs the board link state machine once per frame. */
#include "triforce/amsys.h"
#include <dolphin.h>
#include "triforce/amexi.h"
#include "triforce/jvsio_access.h"
#include "triforce/amsock.h"
#include "triforce/amnet.h"
#include <string.h>

#include "triforce/net_packet.h"

/* amcoin's CoinSlot (coin_config.h). */
typedef struct AmCoinSlot {
    /* 0x0 */ u32 credits;
    /* 0x4 */ u32 coins;     /* coins toward the next credit */
    /* 0x8 */ u32 perCredit;
    /* 0xC */ u16 bonus;     /* coins toward the next bonus coin */
    /* 0xE */ u16 service;   /* service credits given */
} AmCoinSlot;

typedef struct AmOutputCfg {
    /* 0x0 */ u8 type;
    /* 0x1 */ u8 reg1; /* AmJvs_Update writes these to baseboard output */
    /* 0x2 */ u8 reg0; /* registers 1 (low 6 bits), 0, 7, 8 and 9 */
    /* 0x3 */ u8 reg7;
    /* 0x4 */ u8 reg8;
    /* 0x5 */ u8 reg9;
    /* 0x6 */ u8 pad[10];
} AmOutputCfg;

typedef struct AmBackup {
    /* 0x000 */ u8 version;
    /* 0x001 */ u8 pad01[5];
    /* 0x006 */ u8 region[2];
    /* 0x008 */ u8 gameId[8];
    /* 0x010 */ u8 coinCfg[0x20];
    /* 0x030 */ AmCoinSlot slot[4];
    /* 0x070 */ u8 coinStats[0x40]; /* CoinStats */
    /* 0x0B0 */ AmOutputCfg outCfg;
    /* 0x0C0 */ u8 padC0[0x134];
} AmBackup;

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
    /* 0x84 */ u8 pad84[0x80];
} AmSys;

typedef struct AmThread {
    /* 0x0000 */ OSThread thread;
    /* 0x0318 */ u8 stack[0x1000];
    /* 0x1318 */ OSMessageQueue queue;
    /* 0x1338 */ void* msgs[0x10];
} AmThread;

typedef struct AmBackupDesc {
    char id[8];
    u32 size;
    u32 flags;
} AmBackupDesc;


/* ambackup.h, amcoin.h and amjvs.h type these on their own structs (BackupConfig, CoinConfig, JvsOutCfg), and BackupInit clashes with this unit's descriptor outright (checked 12-25); this unit passes its own AmBackup and buffers. */
extern int BackupWriteSlot0(unsigned long chan, void* data);
extern int BackupRead(unsigned long chan, void* data);
extern int AmBackup_Shutdown(void);
extern s32 BackupInit(const AmBackupDesc* desc);
extern void AmCoin_GetStats(void* p);
extern void AmCoin_GetSlots(void* p);
extern void AmCoin_GetConfig(void* p);
extern s32 AmCoin_TakeDirty(s32 kind);
extern int AmCoin_Clear(void);
extern void AmCoin_Init(void* a, void* b, void* c);
extern void AmCoin_ApplyConfigBytes(void* p, u32 cfg);
extern void AmJvs_SetBaseOutput(void* p);
extern int AmJvs_Shutdown(void);
extern s32 AmJvs_Init(void);

/* this unit's own data, defined at the end of the file (where its .bss order puts it) */
extern AmThread g_amSendThread;
extern AmThread g_amIrqThread;
extern AmBackup g_amBackup;
extern AmSys g_amSys;

/* as the block above: defined at the end of the file */
extern u32 g_amSysNetRetries;
extern u32 g_amSysNetWaitTicks;
extern u8 g_amSysNetChan;
extern s32 g_amSysExiRefCount;

static const AmBackupDesc BackupDesc = {"ACBU0001", 0x1F4, 0x83};
static const AmOutputCfg DefaultOutputCfg = {0x20, 0x0E, 0x1A, 0xFF, 0xFF, 0xFF};

#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

/* Puts the dash of a board serial in place ("xxxx-..."), moving the rest of
 * the 17 bytes up one. */
static inline void InsertDash(char* s) {
    s32 i;

    if (s[4] != '-') {
        for (i = 16; i > 4; i--) {
            s[i] = s[i - 1];
        }
        s[i] = '-';
    }
}

/* The boards' versions, serials, region and game id gathered at start-up. */
AmInfo* AmSys_GetInfo(void) {
    return &g_amSys.info;
}

/* AmSys_Update's states: find the media board, set it up and wait for its
 * IP, then the same for the network board if there is one. STOPPED is
 * where a failure ends; READY is reached with or without a network board. */
enum AmSysState {
    AMSYS_STOPPED,
    AMSYS_DETECT,
    AMSYS_SETUP_MEDIA,
    AMSYS_MEDIA_IP,
    AMSYS_READY,
    AMSYS_SETUP_NET,
    AMSYS_NET_IP
};

/* Whether the media board search has finished (with or without a network
 * board). */
BOOL AmSys_IsStarted(void) {
    return g_amSys.state >= AMSYS_READY;
}

/* Whether AmSys_Init got the JVS chain up. */
u32 AmSys_IsReady(void) {
    return g_amSys.ready;
}

/* Checks the saved baseboard output settings (they go to AmJvs_SetBaseOutput)
 * and clamps what is out of range: registers 1 and 0 to 10-60, 7-9 to
 * 155-255, and register 0 to at most 11220 divided by the largest of 7-9. A setting of another type is replaced
 * by the default. FALSE if anything was changed. */
BOOL AmSys_ValidateOutputCfg(AmOutputCfg* cfg) {
    BOOL ok = TRUE;
    u32 max;

    if (cfg == NULL) {
        return FALSE;
    }
    switch (cfg->type) {
    case 0x20:
        if (cfg->reg1 < 10 || cfg->reg1 > 60) {
            cfg->reg1 = CLAMP(cfg->reg1, 10, 60);
            ok = FALSE;
        }
        if (cfg->reg0 < 10 || cfg->reg0 > 60) {
            cfg->reg0 = CLAMP(cfg->reg0, 10, 60);
            ok = FALSE;
        }
        if (cfg->reg7 < 155 || cfg->reg7 > 255) {
            cfg->reg7 = CLAMP(cfg->reg7, 155, 255);
            ok = FALSE;
        }
        if (cfg->reg8 < 155 || cfg->reg8 > 255) {
            cfg->reg8 = CLAMP(cfg->reg8, 155, 255);
            ok = FALSE;
        }
        if (cfg->reg9 < 155 || cfg->reg9 > 255) {
            cfg->reg9 = CLAMP(cfg->reg9, 155, 255);
            ok = FALSE;
        }
        max = cfg->reg7;
        if (max < cfg->reg8) {
            max = cfg->reg8;
        }
        if (max < cfg->reg9) {
            max = cfg->reg9;
        }
        if (max * cfg->reg0 > 11220) {
            ok = FALSE;
            cfg->reg0 = 11220 / max;
        }
        break;
    default:
        *cfg = DefaultOutputCfg;
        return FALSE;
    }
    return ok;
}

s32 AmSys_LoadFirmware(u8 id);

/* Once a frame: steps the media board and network board start-up (see the
 * states above). Always 0. */
s32 AmSys_Update(void) {
    AmSys* s = &g_amSys;
    AmFirm* firm;
    AmInfo* info;
    s32 i;
    u32 ip;
    u16 ver;
    u16 netVer;

    switch (s->state) {
    case AMSYS_STOPPED:
    case AMSYS_READY:
        break;
    case AMSYS_DETECT:
        g_amSys.mbId = Net_DetectMediaBoard();
        if (g_amSys.mbId == 0) {
            s->state = AMSYS_STOPPED;
            break;
        }
        s->state = AMSYS_SETUP_MEDIA;
        AmSys_LoadFirmware(g_amSys.mbId);
    case AMSYS_SETUP_MEDIA:
        firm = &g_amSys.firm;
        if (Net_SetupDevice(g_amSys.mbId, (struct NetBlob *)&firm->size) != 0) {
            break;
        }
        g_amSys.numCoin = Net_GetCoinSlotCount();
        if (g_amSys.ownFirm != 0 && firm->size != 0 && firm->buf != NULL) {
            firm->size = 0;
            OSFreeToHeap(__OSCurrHeap, firm->buf);
            firm->buf = NULL;
        }
        s->state = AMSYS_MEDIA_IP;
        g_amSysNetWaitTicks = 0;
        g_amSysNetRetries = 0;
        g_amSysNetChan = 0;
    case AMSYS_MEDIA_IP:
        if (g_amSysNetWaitTicks == 0) {
            g_amSysNetChan = NetSys_RequestIp(0, 1);
            if (g_amSysNetChan == 0) {
                s->state = AMSYS_STOPPED;
                break;
            }
        }
        ip = 0;
        if (NetSys_PollIpReply(g_amSysNetChan, &ip) != 0) {
            if (++g_amSysNetWaitTicks < 60) {
                break;
            }
            if (++g_amSysNetRetries >= 10) {
                s->state = AMSYS_STOPPED;
            }
            g_amSysNetWaitTicks = 0;
            NetChan_Free(g_amSysNetChan);
            g_amSysNetChan = 0;
            Net_ResetDevice(g_amSys.mbId);
            break;
        }
        g_amSysNetChan = 0;
        Net_SetBase(0, ip);
        info = &g_amSys.info;
        ver = 0;
        NetSys_GetMediaVersion(&ver, NULL);
        info->mbVer[1] = ver;
        info->mbVer[0] = (ver >> 8) & 0xFF;
        NetSys_GetMediaSerial(info->mbSerial);
        if (info->mbSerial[4] != '-') {
            for (i = 16; i > 4; i--) {
                info->mbSerial[i] = info->mbSerial[i - 1];
            }
            info->mbSerial[i] = '-';
        }
        g_amSys.ip = ip;
        g_amSys.netId = Net_AddDevice(g_amSys.mbId);
        if (g_amSys.netId == 0) {
            s->state = AMSYS_READY;
            break;
        }
        s->state = AMSYS_SETUP_NET;
    case AMSYS_SETUP_NET:
        if (Net_SetupDevice(g_amSys.netId, NULL) != 0) {
            break;
        }
        s->state = AMSYS_NET_IP;
        g_amSysNetWaitTicks = 0;
        g_amSysNetRetries = 0;
        g_amSysNetChan = 0;
    case AMSYS_NET_IP:
        if (g_amSysNetWaitTicks == 0) {
            g_amSysNetChan = NetSys_RequestIp(NET_FIND_REVERSE, 1);
            if (g_amSysNetChan == 0) {
                s->state = AMSYS_STOPPED;
                break;
            }
        }
        ip = 0;
        if (NetSys_PollIpReply(g_amSysNetChan, &ip) != 0) {
            if (++g_amSysNetWaitTicks < 60) {
                break;
            }
            /* Giving up clears netId before the reset below, so that resets
             * device 0, which does not exist (original_bugs.md). */
            if (++g_amSysNetRetries >= 10) {
                s->state = AMSYS_READY;
                g_amSys.netId = 0;
            }
            g_amSysNetWaitTicks = 0;
            NetChan_Free(g_amSysNetChan);
            g_amSysNetChan = 0;
            Net_ResetDevice(g_amSys.netId);
            break;
        }
        g_amSysNetChan = 0;
        info = &g_amSys.info;
        netVer = 0;
        NetSys_GetNetVersion(&netVer, NULL);
        info->netVer[1] = netVer;
        info->netVer[0] = (netVer >> 8) & 0xFF;
        NetSys_GetNetSerial(info->netSerial);
        if (info->netSerial[4] != '-') {
            for (i = 16; i > 4; i--) {
                info->netSerial[i] = info->netSerial[i - 1];
            }
            info->netSerial[i] = '-';
        }
        s->state = AMSYS_READY;
        break;
    }
    return 0;
}

/* Writes the coin slots and statistics to the backup when AmCoin changed
 * them. 6 if the backup was busy (tried again next time), 1 on a write error. */
s32 AmSys_SaveCoinBackup(void) {
    s32 ret = 0;
    AmBackup* bk = &g_amBackup;
    s32 r;

    if (AmCoin_TakeDirty(1)) {
        AmCoin_GetSlots(bk->slot);
        g_amSys.dirty = 1;
    }
    if (AmCoin_TakeDirty(2)) {
        AmCoin_GetStats(bk->coinStats);
        g_amSys.dirty = 1;
    }
    if (g_amSys.dirty != 0) {
        r = BackupWriteSlot0(0, bk);
        if (r == 5) { /* AMBACKUP_BUSY (ambackup.h, which this unit cannot include) */
            ret = 6;
        } else if (r != 0) {
            ret = 1;
        }
        if (r != 5) {
            g_amSys.dirty = 0;
        }
    }
    return ret;
}

/* Thread: sends each network channel that AmSys_QueueSend posts. */
s32 AmSys_SendThread(OSMessageQueue* queue) {
    void* msg;

    while (OSReceiveMessage(queue, &msg, 1)) {
        Net_SendChannel((u8)(u32)msg);
    }
    return 0;
}

/* Thread: waits for network interrupts and handles their channel. */
s32 AmSys_IrqThread(void) {
    u8 ch;

    while (Net_WaitIrq(&ch)) {
        Net_HandleIrq(ch);
    }
    return 0;
}

/* Net hooks: hand a channel to the send or interrupt thread. */
s32 AmSys_QueueSend(u8 ch) {
    OSSendMessage(&g_amSendThread.queue, (void*)(u32)ch, 1);
    return 0;
}

s32 AmSys_QueueIrq(u8 ch) {
    OSSendMessage(&g_amIrqThread.queue, (void*)(u32)ch, 1);
    return 0;
}

/* Fills a thread stack with "SEGA" so its use can be seen. */
static inline void FillStack(AmThread* t) {
    s32 i;

    for (i = 0; i < 0x1000; i += 4) {
        t->stack[i + 0] = 'S';
        t->stack[i + 1] = 'E';
        t->stack[i + 2] = 'G';
        t->stack[i + 3] = 'A';
    }
}

/* Starts the interrupt and send threads (priority 8, 4 KB stacks) and hooks
 * them into the network code. */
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
    Net_SetIrqHook(AmSys_QueueIrq);
    Net_SetSendHook(AmSys_QueueSend);
}

/* Reads the media board's firmware from the disc (firmware.asic, for board
 * 0x29 only) unless the caller passed one. 1 if it could not be read. */
s32 AmSys_LoadFirmware(u8 id) {
    DVDFileInfo fi;
    AmFirm firm;
    s32 entry;

    if (g_amSys.firm.size != 0 && g_amSys.firm.buf != NULL) {
        return 0;
    }
    switch (id) {
    case 0x29:
        entry = DVDConvertPathToEntrynum("firmware.asic");
        if (entry < 0) {
            return 1;
        }
        DVDFastOpen(entry, &fi);
        memset(&firm, 0, sizeof(firm));
        firm.size = fi.length;
        firm.buf = OSAllocFromHeap(__OSCurrHeap, fi.length);
        if (firm.buf == NULL) {
            DVDClose(&fi);
            return 1;
        }
        if (DVDReadPrio(&fi, firm.buf, firm.size, 0, 2) < firm.size) {
            OSFreeToHeap(__OSCurrHeap, firm.buf);
            DVDClose(&fi);
            return 1;
        }
        DVDClose(&fi);
        g_amSys.firm = firm;
        g_amSys.ownFirm = 1;
        break;
    }
    return 0;
}

/* Stops JVS, the network, the coin counter and the backup. */
s32 AmSys_Shutdown(void) {
    AmJvs_Shutdown();
    Net_Shutdown();
    AmCoin_Clear();
    AmBackup_Shutdown();
    memset(&g_amSys, 0, sizeof(AmSys));
    return 0;
}

/* The current date as 8 bytes: year - 2000, month 1-12, day, hour, minute,
 * second, weekday, 0. */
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

/* Starts the AM system: reads the backup (or starts a new one), applies the
 * caller's coin options, starts the coin counter, the network and its
 * threads and the JVS chain, then fills the board info. Of opt.keep, bit 0
 * set clears each slot's credits, while bits 1-3 clear (when not set) the
 * coins toward the next credit, the bonus count and the service count; this game never gets there, as its boot
 * code sets clearCoin. 2 backup, 3 network, 4 JVS failed. */
s32 AmSys_Init(s32 mode, s32 netArg, AmOptions* optIn) {
    AmBackup* bk = &g_amBackup;
    AmOptions opt;
    AmInfo* info;
    s32 i;
    u32 r;

    g_amSysExiRefCount = 0;
    memset(&g_amSys, 0, sizeof(AmSys));
    g_amSys.ready = 0;
    g_amSys.mode = mode;
    g_amSys.dirty = 0;
    g_amSys.state = AMSYS_DETECT;
    g_amSys.mbId = 0;
    g_amSys.netId = 0;
    g_amSys.numCoin = 8;
    if (optIn != NULL) {
        memcpy(&opt, optIn, sizeof(AmOptions));
    } else {
        memset(&opt, 0, sizeof(AmOptions));
    }
    if (opt.firm.size != 0 && opt.firm.buf != NULL) {
        g_amSys.firm = opt.firm;
        g_amSys.ownFirm = 0;
    }
    if (BackupInit(&BackupDesc) != 0) {
        return 2;
    }
    r = BackupRead(0, bk);
    if (r == 1) {
        memset(bk, 0, sizeof(AmBackup));
        bk->version = 1;
        bk->outCfg = DefaultOutputCfg;
        g_amSys.dirty = 1;
    } else if (r != 0) {
        g_amSys.dirty = 1;
    }
    if (bk->version < 1) {
        bk->version = 1;
        g_amSys.dirty = 1;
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
        g_amSys.dirty = 1;
    } else {
        for (i = 0; i < bk->coinCfg[2]; i++) {
            if (opt.keep & 1) {
                bk->slot[i].credits = 0;
                g_amSys.dirty = 1;
            }
            if (~opt.keep & 2) {
                bk->slot[i].coins = 0;
                g_amSys.dirty = 1;
            }
            if (~opt.keep & 4) {
                bk->slot[i].bonus = 0;
                g_amSys.dirty = 1;
            }
            if (~opt.keep & 8) {
                bk->slot[i].service = 0;
                g_amSys.dirty = 1;
            }
        }
    }
    AmCoin_Init(bk->coinCfg, bk->slot, bk->coinStats);
    if (AmCoin_TakeDirty(0)) {
        AmCoin_GetConfig(bk->coinCfg);
        g_amSys.dirty = 1;
    }
    if (AmCoin_TakeDirty(1)) {
        AmCoin_GetSlots(bk->slot);
        g_amSys.dirty = 1;
    }
    if (AmCoin_TakeDirty(2)) {
        AmCoin_GetStats(bk->coinStats);
        g_amSys.dirty = 1;
    }
    if (!AmSys_ValidateOutputCfg(&bk->outCfg)) {
        g_amSys.dirty = 1;
    }
    if (g_amSys.dirty != 0) {
        BackupWriteSlot0(0, bk);
        g_amSys.dirty = 0;
    }
    if (Net_Init(netArg) != 0) {
        return 3;
    }
    Net_SetSharedBlock(0, bk->coinStats);
    info = &g_amSys.info;
    Net_SetSharedBlock(1, info);
    AmSys_StartNetThreads();
    if (AmJvs_Init() != 0) {
        return 4;
    }
    AmJvs_SetBaseOutput(&bk->outCfg);
    g_amSys.ready = 1;
    memcpy(info->region, bk->region, 2);
    memcpy(info->firmVer, Jvs_GetTxResultPtr() + JVSRES_FIRM_VER, 2);
    memcpy(info->fpgaVer, Jvs_GetTxResultPtr() + JVSRES_FPGA_VER, 2);
    memcpy(info->gameId, bk->gameId, 8);
    info->commVer = Jvs_GetTxResultPtr()[JVSRES_BOARD_INFO];
    info->boardId = *(u16*)(Jvs_GetTxResultPtr() + JVSRES_BOARD_INFO + 2);
    memcpy(info->serial, Jvs_GetTxResultPtr() + JVSRES_SERIAL, 0x10);
    if (info->serial[4] != '-') {
        for (i = 16; i > 4; i--) {
            info->serial[i] = info->serial[i - 1];
        }
        info->serial[i] = '-';
    }
    GetDate(info->date);
    return 0;
}

/* EXI access shared by the AM libraries: only the first acquire connects and
 * the last release disconnects. */
s32 AmSys_ExiRelease(s32 chan) {
    if (--g_amSysExiRefCount == 0) {
        return exi_disconnect(chan);
    }
    return 1;
}

s32 AmSys_ExiAcquire(s32 chan, s32 dev) {
    if (g_amSysExiRefCount++ == 0) {
        return exi_connect2(chan, dev);
    }
    return 1;
}

/* CW allocates these deferred zero-initialized definitions in reverse order. */
s32 g_amSysExiRefCount;
u8 g_amSysNetChan;
u32 g_amSysNetWaitTicks;
u32 g_amSysNetRetries;
AmSys g_amSys;
AmBackup g_amBackup;
AmThread g_amIrqThread;
AmThread g_amSendThread;
