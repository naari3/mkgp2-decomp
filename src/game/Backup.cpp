/* The backup record (g_backupData, published as g_backupShadowCopy)
 * @ 0x80073F6C..0x80076370: the PCB id to IP address table lookups, factory
 * defaults, publishing, the card capture stamp, the time attack records, the clear commands of the test mode, the
 * operation clock, the opening-hours gate, the per-frame delayed write, the
 * shutdown commit and the boot-time load. */

extern "C" {
#include "game/Backup.h"
#include "game/PCBCheck.h"
#include "triforce/acsocket.h"
#include "triforce/ambackup.h"
#include "game/os_time.h"
#include "game/types/BackupData.h"
#include "game/types/OSCalendarTime.h"
extern void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td);
#include "game/types/CoinCounters.h"
#include "game/types/HiScoreName.h"
#include "game/types/OperationClockState.h"
#include "game/types/PlayStats.h"

#include "game/types/PcbIpEntry.h"

/* The speed table of the shared header opens this file's .rodata
 * (0x80310DE0..0x803114C0), as in every unit that includes it. */
#include "game/speed_curves.h"
#include "game/BootDispatcher.h"
#include "game/clGame.h"
#include "game/GameIds.h"

/* Each cabinet's own address and the address of its peer. */
PcbIpEntry g_pcbIpTable[4] = {
    { "192.168.29.150", "192.168.29.104" },
    { "192.168.29.151", "192.168.29.105" },
    { "192.168.29.152", "192.168.29.106" },
    { "192.168.29.153", "192.168.29.107" }
};
#include "game/Debug.h"

typedef wchar_t wchar;

/* The unit's small zero data, 0x806D1110..0x806D1130, in address order. */
int g_frameCounter;
int g_bootCountdownFrames;
const char *g_buildTime; /* __TIME__ of the build */
const char *g_buildDate; /* __DATE__ of the build, "Feb  6 2007" */
unsigned char g_backupAvailable;
int g_backupWriteDelay;
int g_backupBusy;
int g_taLastInsertedRank; /* last inserted rank */
/* The name and the kart of each cup's default records: full-width
 * "Mario", "DK", "Wario", "Pac", "KING" and "Peach" (Shift-JIS codes). */
#define W_MARIO L"\x826C\x8281\x8292\x8289\x828F"
#define W_DK    L"\x8263\x826A"
#define W_WARIO L"\x8276\x8281\x8292\x8289\x828F"
#define W_PAC   L"\x826F\x8281\x8283"
#define W_KING  L"\x826A\x8268\x826D\x8266"
#define W_PEACH L"\x826F\x8285\x8281\x8283\x8288"
const wchar *g_defaultHiScoreNames[9] = {
    W_MARIO, W_MARIO, W_DK, W_WARIO, W_PAC, W_KING, W_PEACH, W_PEACH, W_PEACH
};
static const int sDefaultHiScoreKarts[9] = { 0, 0, 6, 2, 8, 4, 3, 3, 3 };
/* .bss: the working record, its published copy, the operation clock and
 * the boot read descriptor, in this order. */
BackupData g_backupData;
BackupData g_backupShadowCopy;
OperationClockState g_operationClock;
BackupConfig g_backupReadDesc;
unsigned char g_scheduleGateReload = 1;
unsigned char g_scheduleGateValue = 1;

/* triforce/amcoin.h takes a CoinStats *; this unit fills its own CoinCounters view */
extern void AmCoin_GetStats(CoinCounters *out);
extern int BackupWriteSlot1(unsigned int chan, void *data);
#include "game/CreditMgr.h"
#include "game/clInputJAMMA.h"
#include "game/types/mem_fns.h"
extern unsigned int wcslen(const wchar *s); /* MSL_C/wstring.h needs MSL's cstddef, not on the game units' include path */
#include "game/PlayStats.h"
#include "game/OperationClockState.h"

} /* extern "C" */

extern "C" int Backup_LoadFromMemoryOrInit(void);

/* The boot-time load of the record. */
void GameBoot_Init(void) {
    g_operationClock.Reset();
    g_operationClock.StartTick();
    g_scheduleGateReload = 1;
    g_scheduleGateValue = 0;
    g_backupWriteDelay = 0;
    g_backupAvailable = 1;
    g_bootCountdownFrames = 0x708;
    g_frameCounter = 0;
    Backup_LoadFromMemoryOrInit();
    Backup_ClearBookkeeping();
    g_backupShadowCopy = g_backupData;
    memcpy(g_backupReadDesc.id, "MARIO KART", 8);
    g_backupReadDesc.size = 0x6a20;
    g_backupReadDesc.flags = 0x11;
    if (BackupReadConfigured(0, &g_backupData, &g_backupReadDesc) != 0 || g_backupData.version != 15 || g_backupData.w08 != 0) {
        Backup_ClearAll();
        Backup_PublishShadowCopy_Inline();
        CreditMgr_ResetState(1);
        g_backupWriteDelay = 4;
    } else {
        CreditMgr_ResetState(0);
    }
    g_backupShadowCopy = g_backupData;
    PcbIdToIpAndModify(0);
    g_backupData.options.debugDisplay = 0;
    Backup_PublishShadowCopy_Inline();
    /* __TIME__ and __DATE__ of the original build. */
    g_buildTime = "20:29:25";
    g_buildDate = "Feb  6 2007";
}

/* Commits the operation clock and play-time stats on shutdown. */
void Backup_Shutdown(void)
{
    if (g_backupAvailable != 0) {
        g_operationClock.CommitDelta();
        PlayStats_AddTotalPlaySeconds(g_operationClock.deltaSeconds);
        PlayStats_PublishStatsBlockShadow();
        g_backupAvailable = 0;
    }
}

void FrameUpdate(void)
{
    if (g_backupWriteDelay != 0 && --g_backupWriteDelay <= 0) {
        const unsigned short *const bits = g_jvsOperatorBits;
        BackupData *const data = &g_backupData;
        data->accelCalib = bits[5];
        data->brakeCalib = bits[6];
        Backup_PublishShadowCopy_Inline();
    }
    if (g_bootCountdownFrames > 0) --g_bootCountdownFrames;
    ++g_frameCounter;
}

/* Publishes the working copy when the backup is available and idle;
 * returns 1 on publish, 0 otherwise. */
int Backup_PublishShadowCopy_Inline(void) {
    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }
    BackupWriteSlot1(0, &g_backupData);
    g_backupShadowCopy = g_backupData;
    return 1;
}

static inline int in_window(OSCalendarTime *time) {
    int now = time->hour * 60 + time->min;
    int start;
    int day = time->wday;

    start = g_backupData.schedule.day[day].hour * 60 + g_backupData.schedule.day[day].minute;
    if (g_backupData.schedule.day[day].hour != 0 && start - 10 <= now && now <= start + 10) {
        return 1;
    }
    if (time->hour != 0) {
        return 0;
    }
    day -= 1;
    if (day == -1) {
        day = 6;
    }
    if (g_backupData.schedule.day[day].hour != 0) {
        start = g_backupData.schedule.day[day].hour * 60 + g_backupData.schedule.day[day].minute;
        now += 0x5A0;
        if (start - 10 <= now && now <= start + 10) {
            return 1;
        }
    }
    return 0;
}

void ServiceMode_UpdateScheduleGate(void) {
    OSCalendarTime time;

    if (PcbSync_AlwaysZero_Stub() || g_scheduleGateReload != 0) {
        g_scheduleGateValue = CardRwOff_Get();
        g_scheduleGateReload = 0;
    }
    if (CardRwAvailable_Get() && g_scheduleGateValue != 1) {
        OSTicksToCalendarTime(OSGetTime(), &time);
        CardRwOff_Set(in_window(&time));
    }
}

unsigned int OperationClock_GetLifetimeSeconds(void) {
    unsigned int seconds = g_backupData.stats.totalPlaySeconds;
    g_operationClock.RefreshCurrent();
    seconds += g_operationClock.currentSeconds;
    if (seconds > 99999999U) seconds = 99999999U;
    return seconds;
}

/* Session-time commit and lifetime statistics facade. */
void OperationClock_Commit(void) {
    if (g_backupAvailable) {
        g_operationClock.CommitDelta();
        PlayStats_AddTotalPlaySeconds(g_operationClock.deltaSeconds);
        PlayStats_PublishStatsBlockShadow();
        g_operationClock.Reset();
        g_operationClock.StartTick();
    }
}

/* Reset the backup to defaults; on a cold start also clear the play stats
 * and restart the operation clock. */
void Backup_ClearAll(void)
{
    Backup_LoadFromMemoryOrInit();
    Backup_ClearHiScores();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        memset(&g_backupData.stats, 0, sizeof(g_backupData.stats));
        PlayStats_Clear();
        g_operationClock.CommitDelta();
        g_operationClock.Reset();
        g_operationClock.StartTick();
    }
}

/* Resets every best-time slot of the backup working copy to 599.999 s and
 * refills the top-10 name records with each course's default name/kart.
 * Returns 0 when the backup is unavailable or busy. */
int Backup_ClearHiScores(void)
{
    int i;
    int course;
    int j;
    int k;
    int rank;
    int c;

    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        for (course = 0; course < 9; course++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 2; k++) {
                    HiScoreName *names = g_backupData.names[i][course][j][k];
                    float *times = g_backupData.times[i][course][j][k];
                    for (rank = 0; rank < 50; rank++) {
                        times[rank] = 599.999f;
                        if (rank < 10) {
                            HiScoreName *rec = &names[rank];
                            for (int k = 0; k < 6; k++) rec->name[k] = 0;
                            for (c = 0; c < wcslen(g_defaultHiScoreNames[course]) && c < 5; c++) {
                                rec->name[c] = g_defaultHiScoreNames[course][c];
                            }
                            rec->kart = sDefaultHiScoreKarts[course];
                            rec->extra[0] = 0;
                            rec->extra[1] = 0;
                            rec->extra[2] = 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

/* Clear the play stats and restart the operation clock. Only allowed on a
 * cold start; returns 1 when cleared. */
int Backup_ClearBookkeeping(void)
{
    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }
    memset(&g_backupData.stats, 0, sizeof(g_backupData.stats));
    PlayStats_Clear();
    g_operationClock.CommitDelta();
    g_operationClock.Reset();
    g_operationClock.StartTick();
    return 1;
}

/* Inserts a finished time into the
 * current course's best-time list and, for a top-10 time, its name record. */
extern "C" int TaRecord_InsertResult(wchar *name, unsigned char e0, unsigned char e1, unsigned char e2, int kart, float time)
{
    int cc = g_ccClass;
    int cls = cc - 1;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    int i;
    HiScoreName *names;
    float *times;
    int j;
    int k;
    int n;

    g_taLastInsertedRank = -1;
    if (cc == CCCLASS_50) return -1;
    if (cls < 0 || cls >= 2) return -1;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return -1;
    if (longRound < 0 || longRound >= 2) return -1;
    if (reverse < 0 || reverse >= 2) return -1;

    names = g_backupData.names[cls][cup][longRound][reverse];
    times = g_backupData.times[cls][cup][longRound][reverse];
    for (i = 0; i < 50; i++) {
        if (time < times[i]) {
            g_taLastInsertedRank = i;
            break;
        }
    }
    if (g_taLastInsertedRank >= 0) {
        for (j = 49; j > g_taLastInsertedRank; j--) {
            times[j] = times[j - 1];
        }
        times[g_taLastInsertedRank] = time;
        if (g_taLastInsertedRank < 10) {
            for (k = 9; k > g_taLastInsertedRank; k--) {
                for (n = 0; n < 6; n++) {
                    names[k].name[n] = names[k - 1].name[n];
                }
                names[k].kart = names[k - 1].kart;
                names[k].extra[0] = names[k - 1].extra[0];
                names[k].extra[1] = names[k - 1].extra[1];
                names[k].extra[2] = names[k - 1].extra[2];
            }
            for (n = 0; n < 6; n++) {
                names[g_taLastInsertedRank].name[n] = name[n];
            }
            names[g_taLastInsertedRank].kart = kart;
            names[g_taLastInsertedRank].extra[0] = e0;
            names[g_taLastInsertedRank].extra[1] = e1;
            names[g_taLastInsertedRank].extra[2] = e2;
        }
    }
    return g_taLastInsertedRank;
}

int TaRecord_GetLastInsertedRank(void) {
    return g_taLastInsertedRank;
}

float TaRecord_GetTime_Current(int index) {
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    return TaRecord_GetTime_Indexed(index, cc, cup, longRound, reverse);
}

float TaRecord_GetTime_Indexed(int index, int cc, int cup, int longRound, int reverse) {
    if (cc == CCCLASS_50) return 0.0f;
    if (cc < CCCLASS_50 || cc >= CCCLASS_COUNT) return 0.0f;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return 0.0f;
    if (longRound < 0 || longRound >= 2) return 0.0f;
    if (reverse < 0 || reverse >= 2) return 0.0f;
    if (index < 0 || index >= 10) return 0.0f;
    return g_backupData.times[cc - 1][cup][longRound][reverse][index];
}

struct TaEntry *TaRecord_GetEntry_Current(int index) {
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    return TaRecord_GetEntry_Indexed(index, cc, cup, longRound, reverse);
}

struct TaEntry *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse) {
    if (cc == CCCLASS_50) return 0;
    if (cc < CCCLASS_50 || cc >= CCCLASS_COUNT) return 0;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return (struct TaEntry *)&g_backupData.names[cc - 1][cup][longRound][reverse][index];
}

/* Captures the calendar time into the record, then publishes it. */
void card_backup(void)
{
    OSCalendarTime calendar;
    OSTicksToCalendarTime(OSGetTime(), &calendar);
    g_backupData.card.savedAt = calendar;
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        g_backupShadowCopy = g_backupData;
    }
}

static inline unsigned int CalendarSeconds(const OSCalendarTime *time)
{
    return (time->year - 2000) * 32140800
        + time->mon * 2678400 + (time->mday - 1) * 86400
        + time->hour * 3600 + time->min * 60 + time->sec;
}

extern "C" unsigned char Backup_HoursSinceSaveAtLeast(unsigned int threshold)
{
    OSCalendarTime boot;
    OSCalendarTime now;
    OSTicksToCalendarTime(g_backupData.time, &boot);
    OSTicksToCalendarTime(OSGetTime(), &now);
    return (CalendarSeconds(&now) - CalendarSeconds(&boot)) / 3600 >= threshold;
}

/* Stamps the backup working copy with OSGetTime() and, when backup is
 * available and idle, publishes it to g_backupShadowCopy.d. */
void Backup_PublishShadowCopy(void) {
    g_backupData.time = OSGetTime();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        g_backupShadowCopy = g_backupData;
    }
}

/* Fills the backup working copy with the factory settings: game options,
 * calibration defaults and the coin/credit counters read back from the
 * coin unit, then stamps it with the current time.  Returns 0 when the
 * backup is unavailable or busy. */
int Backup_LoadFromMemoryOrInit(void)
{
    CoinCounters coins;

    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }

    g_backupData.options.region = 0;
    g_backupData.options.cabinet = 1;
    g_backupData.options.steeringPower = 2;
    g_backupData.options.camera = 1;
    g_backupData.options.debugDisplay = 0;
    g_backupData.options.b28 = 0;
    g_backupData.options.vsBonus = 0;
    if (g_backupData.options.region == 0) {
        g_backupData.options.cardRw = 1;
        g_backupData.options.cardRwAvailable = 1;
        g_backupData.options.coin = 1;
        g_backupData.options.speedKmh = 1;
    } else if (g_backupData.options.region == 1) {
        g_backupData.options.cardRw = 1;
        g_backupData.options.cardRwAvailable = 1;
        g_backupData.options.coin = 0;
        g_backupData.options.speedKmh = 1;
    } else {
        g_backupData.options.cardRw = 0;
        g_backupData.options.cardRwAvailable = 0;
        g_backupData.options.coin = 0;
        g_backupData.options.b28 = 1;
        g_backupData.options.speedKmh = 0;
    }

    g_backupData.sound.b2B = 0x60;
    g_backupData.sound.volume = 0x0C;
    g_backupData.sound.effectsVolume = 0x08;
    g_backupData.sound.soundMode = 0x78;
    g_backupData.sound.seGain = 0x55;
    g_backupData.sound.soundOption = 0x3F;
    g_backupData.sound.streamVolume = 0x3F;
    g_backupData.steerCalib = 0x7FFF;
    g_backupData.posCalib = 0x1FF;
    g_backupData.accelCalib = 0;
    g_backupData.brakeCalib = 0;
    g_backupData.panel.itemButtonBlue = 1;
    g_backupData.panel.itemButtonRed = 1;
    g_backupData.panel.namCamOffsetY = 0x0C;
    g_backupData.panel.namCamOffsetX = -0x10;
    g_backupData.freeCard.buy = 0;
    g_backupData.freeCard.renew = 0;
    g_backupData.freeCard.rewrite = 0;
    g_backupData.schedule.day[0].hour = 0;
    g_backupData.schedule.day[0].minute = 0;
    g_backupData.schedule.day[1].hour = 0;
    g_backupData.schedule.day[1].minute = 0;
    g_backupData.schedule.day[2].hour = 0;
    g_backupData.schedule.day[2].minute = 0;
    g_backupData.schedule.day[3].hour = 0;
    g_backupData.schedule.day[3].minute = 0;
    g_backupData.schedule.day[4].hour = 0;
    g_backupData.schedule.day[4].minute = 0;
    g_backupData.schedule.day[5].hour = 0;
    g_backupData.schedule.day[5].minute = 0;
    g_backupData.schedule.day[6].hour = 0;
    g_backupData.schedule.day[6].minute = 0;
    g_backupData.card.captured = 0;
    g_backupData.card.printCount = 0;
    g_backupData.card.dispenserEmpty = 0;

    AmCoin_GetStats(&coins);
    g_backupData.coinsSeen = coins.totalCoins;
    g_backupData.creditsSeen = coins.serviceCredits;
    g_backupData.version = 0x0F;
    g_backupData.w08 = 0;
    g_backupData.listenSocket = -1;
    g_backupData.time = OSGetTime();
    return 1;
}

static inline int PcbIdToIp_ResolveId(int id)
{
    if (id <= 0) {
        id = g_backupData.options.cabinet;
    }
    return id;
}

const char *PcbIdToIpString(int id)
{
    if (g_backupAvailable == 0) {
        return 0;
    }
    if (id > 4) {
        return 0;
    }
    return g_pcbIpTable[PcbIdToIp_ResolveId(id) - 1].text;
}

unsigned int PcbIdToIp_GetCached(int id)
{
    const char *ip;

    if (g_backupAvailable == 0) {
        ip = 0;
    } else if (id > 4) {
        ip = 0;
    } else {
        ip = g_pcbIpTable[PcbIdToIp_ResolveId(id) - 1].ip;
    }
    if (ip != 0) {
        return AcSock_InetAddr(ip);
    }
    return 0;
}

/* Applies the IP address of PCB `id` (0: this cabinet) to the network
 * interface. */
int PcbIdToIpAndModify(int id)
{
    int result;

    if (g_backupAvailable == 0) {
        return 0;
    }
    if (id > 4) {
        return 0;
    }
    if (id <= 0) {
        id = g_backupData.options.cabinet;
    }
    DebugPrintf("-------------------START acModifyMyIPAddr(%s);\n", g_pcbIpTable[id - 1].ip);
    result = acModifyMyIPaddr(g_pcbIpTable[id - 1].ip, 0xFFFFFF00);
    DebugPrintf("\nPCB ID%d : 0x%08x = acModifyMyIPaddr(%s, htonl(0xffffff00))\n", id, result, g_pcbIpTable[id - 1].ip);
    if (result == AC_MEDIACMD_OK) {
        DebugPrintf("    AC_MEDIACMD_OK : 正常終了\n");
    }
    if (result == AC_MEDIACMD_ERR) {
        DebugPrintf("    AC_MEDIACMD_ERR : 失敗 (エラー終了)\n");
    }
    if (result == AC_MEDIACMD_ERR_CANNOT_OPEN) {
        DebugPrintf("    AC_MEDIACMD_ERR_CANNOT_OPEN : 失敗 (送信できなかった or 引数異常 or 通信条件違反)\n");
    }
    if (result == AC_MEDIACMD_ERR_NOT_SUPPORTED) {
        DebugPrintf("    AC_MEDIACMD_ERR_NOT_SUPPORTED : 成功 (未対応コマンド)\n");
    }
    if (result == AC_MEDIACMD_ERR_ARG) {
        DebugPrintf("    AC_MEDIACMD_ERR_ARG : 失敗 (引数異常)\n");
    }
    if (result == AC_MEDIACMD_ERR_RES_TIMEOUT) {
        DebugPrintf("    AC_MEDIACMD_ERR_RES_TIMEOUT : 失敗 (応答タイムアウト)\n");
    }
    DebugPrintf("-------------------END %d = acModifyMyIPAddr();\n", result);
    return 1;
}
