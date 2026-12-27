/* ---- Backup.cpp ---- */
/* The backup record (g_backupData, published as g_backupShadowCopy)
 * @ 0x80073F6C..0x8007593C: the PCB id to IP address table lookups, factory defaults, publishing, the card capture
 * stamp, the time attack records, the clear commands of the test mode, the
 * operation clock, the opening-hours gate, the per-frame delayed write and
 * the shutdown commit. g_backupData is the BackupRecord union of
 * game/BackupShadowCopy.h: BackupData plus the two views the copy routines
 * read it through. */

extern "C" {
#define BACKUP_OWNER
#include "game/Backup.h"
#include "triforce/acsocket.h"
#include "game/Backup_GetMinutesSinceBoot_private.h"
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
BackupRecord g_backupData;
BackupRecord g_backupShadowCopy;
OperationClockState g_operationClock;
unsigned char g_scheduleGateReload = 1;
unsigned char g_scheduleGateValue = 1;

/* triforce/amcoin.h takes a CoinStats *; this unit fills its own CoinCounters view */
extern void AmCoin_GetStats(CoinCounters *out);
#include "game/types/mem_fns.h"
extern unsigned int wcslen(const wchar *s); /* MSL_C/wstring.h needs MSL's cstddef, not on the game units' include path */
#include "game/PlayStats.h"
#include "game/OperationClockState.h"
extern unsigned char PcbSync_AlwaysZero_Stub(void);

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
        id = g_backupData.d.cabinet;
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

static inline int PcbIdToIp_ResolveId(int id)
{
    if (id <= 0) {
        id = g_backupData.d.cabinet;
    }
    return id;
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

    g_backupData.d.region = 0;
    g_backupData.d.cabinet = 1;
    g_backupData.d.steeringPower = 2;
    g_backupData.d.camera = 1;
    g_backupData.d.debugDisplay = 0;
    g_backupData.d.b28 = 0;
    g_backupData.d.vsBonus = 0;
    if (g_backupData.d.region == 0) {
        g_backupData.d.cardRw = 1;
        g_backupData.d.cardRwAvailable = 1;
        g_backupData.d.coin = 1;
        g_backupData.d.speedKmh = 1;
    } else if (g_backupData.d.region == 1) {
        g_backupData.d.cardRw = 1;
        g_backupData.d.cardRwAvailable = 1;
        g_backupData.d.coin = 0;
        g_backupData.d.speedKmh = 1;
    } else {
        g_backupData.d.cardRw = 0;
        g_backupData.d.cardRwAvailable = 0;
        g_backupData.d.coin = 0;
        g_backupData.d.b28 = 1;
        g_backupData.d.speedKmh = 0;
    }

    g_backupData.d.b2B = 0x60;
    g_backupData.d.volume = 0x0C;
    g_backupData.d.effectsVolume = 0x08;
    g_backupData.d.soundMode = 0x78;
    g_backupData.d.seGain = 0x55;
    g_backupData.d.soundOption = 0x3F;
    g_backupData.d.streamVolume = 0x3F;
    g_backupData.d.steerCalib = 0x7FFF;
    g_backupData.d.posCalib = 0x1FF;
    g_backupData.d.accelCalib = 0;
    g_backupData.d.brakeCalib = 0;
    g_backupData.d.itemButtonBlue = 1;
    g_backupData.d.itemButtonRed = 1;
    g_backupData.d.namCamOffsetY = 0x0C;
    g_backupData.d.namCamOffsetX = -0x10;
    g_backupData.d.freeCardBuy = 0;
    g_backupData.d.freeCardRenew = 0;
    g_backupData.d.freeCardRewrite = 0;
    g_backupData.d.schedule[0].hour = 0;
    g_backupData.d.schedule[0].minute = 0;
    g_backupData.d.schedule[1].hour = 0;
    g_backupData.d.schedule[1].minute = 0;
    g_backupData.d.schedule[2].hour = 0;
    g_backupData.d.schedule[2].minute = 0;
    g_backupData.d.schedule[3].hour = 0;
    g_backupData.d.schedule[3].minute = 0;
    g_backupData.d.schedule[4].hour = 0;
    g_backupData.d.schedule[4].minute = 0;
    g_backupData.d.schedule[5].hour = 0;
    g_backupData.d.schedule[5].minute = 0;
    g_backupData.d.schedule[6].hour = 0;
    g_backupData.d.schedule[6].minute = 0;
    g_backupData.d.card.captured = 0;
    g_backupData.d.card.printCount = 0;
    g_backupData.d.card.receiptTest = 0;

    AmCoin_GetStats(&coins);
    g_backupData.d.coinsSeen = coins.totalCoins;
    g_backupData.d.creditsSeen = coins.serviceCredits;
    g_backupData.d.version = 0x0F;
    g_backupData.d.w08 = 0;
    g_backupData.d.listenSocket = -1;
    g_backupData.d.time = OSGetTime();
    return 1;
}

/* Stamps the backup working copy with OSGetTime() and, when backup is
 * available and idle, publishes it to g_backupShadowCopy.d. */
void Backup_PublishShadowCopy(void) {
    g_backupData.d.time = OSGetTime();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}

static inline unsigned int CalendarSeconds(const OSCalendarTime *time)
{
    return (time->year - 2000) * 32140800
        + time->mon * 2678400 + (time->mday - 1) * 86400
        + time->hour * 3600 + time->min * 60 + time->sec;
}

unsigned char Backup_HoursSinceSaveAtLeast(unsigned int threshold)
{
    OSCalendarTime boot;
    OSCalendarTime now;
    OSTicksToCalendarTime(g_backupData.d.time, &boot);
    OSTicksToCalendarTime(OSGetTime(), &now);
    return (CalendarSeconds(&now) - CalendarSeconds(&boot)) / 3600 >= threshold;
}

/* Captures the calendar time into the record, then publishes it. */
void card_backup(void)
{
    OSCalendarTime calendar;
    OSTicksToCalendarTime(OSGetTime(), &calendar);
    g_backupData.d.card.savedAt = calendar;
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}

struct TaEntry *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse) {
    if (cc == CCCLASS_50) return 0;
    if (cc < CCCLASS_50 || cc >= CCCLASS_COUNT) return 0;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return (struct TaEntry *)&g_backupData.d.names[cc - 1][cup][longRound][reverse][index];
}

struct TaEntry *TaRecord_GetEntry_Current(int index) {
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    if (cc == CCCLASS_50) return 0;
    if (cc < CCCLASS_50 || cc >= CCCLASS_COUNT) return 0;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return (struct TaEntry *)&g_backupData.d.names[cc - 1][cup][longRound][reverse][index];
}

float TaRecord_GetTime_Indexed(int index, int cc, int cup, int longRound, int reverse) {
    if (cc == CCCLASS_50) return 0.0f;
    if (cc < CCCLASS_50 || cc >= CCCLASS_COUNT) return 0.0f;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return 0.0f;
    if (longRound < 0 || longRound >= 2) return 0.0f;
    if (reverse < 0 || reverse >= 2) return 0.0f;
    if (index < 0 || index >= 10) return 0.0f;
    return g_backupData.d.times[cc - 1][cup][longRound][reverse][index];
}

float TaRecord_GetTime_Current(int index) {
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    if (cc == CCCLASS_50) return 0.0f;
    if (cc < CCCLASS_50 || cc >= CCCLASS_COUNT) return 0.0f;
    if (cup < 0 || cup >= CUP_MR_CHALLENGE) return 0.0f;
    if (longRound < 0 || longRound >= 2) return 0.0f;
    if (reverse < 0 || reverse >= 2) return 0.0f;
    if (index < 0 || index >= 10) return 0.0f;
    return g_backupData.d.times[cc - 1][cup][longRound][reverse][index];
}

int TaRecord_GetLastInsertedRank(void) {
    return g_taLastInsertedRank;
}

/* Inserts a finished time into the
 * current course's best-time list and, for a top-10 time, its name record. */
int TaRecord_InsertResult(wchar *name, unsigned char e0, unsigned char e1, unsigned char e2, unsigned char kart, float time)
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

    names = g_backupData.d.names[cls][cup][longRound][reverse];
    times = g_backupData.d.times[cls][cup][longRound][reverse];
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
    memset(&g_backupData.d.stats, 0, sizeof(g_backupData.d.stats));
    PlayStats_Clear();
    OperationClockState_CommitDelta(&g_operationClock);
    OperationClockState_Reset(&g_operationClock);
    OperationClockState_StartTick(&g_operationClock);
    return 1;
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
                    HiScoreName *names = g_backupData.d.names[i][course][j][k];
                    float *times = g_backupData.d.times[i][course][j][k];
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

/* Reset the backup to defaults; on a cold start also clear the play stats
 * and restart the operation clock. */
void Backup_ClearAll(void)
{
    Backup_LoadFromMemoryOrInit();
    Backup_ClearHiScores();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        memset(&g_backupData.d.stats, 0, sizeof(g_backupData.d.stats));
        PlayStats_Clear();
        OperationClockState_CommitDelta(&g_operationClock);
        OperationClockState_Reset(&g_operationClock);
        OperationClockState_StartTick(&g_operationClock);
    }
}

/* Session-time commit and lifetime statistics facade. */
void OperationClock_Commit(void) {
    if (g_backupAvailable) {
        OperationClockState_CommitDelta(&g_operationClock);
        PlayStats_AddTotalPlaySeconds(g_operationClock.deltaSeconds);
        PlayStats_PublishStatsBlockShadow();
        OperationClockState_Reset(&g_operationClock);
        OperationClockState_StartTick(&g_operationClock);
    }
}

unsigned int OperationClock_GetLifetimeSeconds(void) {
    unsigned int seconds = g_backupData.d.stats.totalPlaySeconds;
    OperationClockState_RefreshCurrent(&g_operationClock);
    seconds += g_operationClock.currentSeconds;
    if (seconds > 99999999U) seconds = 99999999U;
    return seconds;
}

static inline int in_window(OSCalendarTime *time) {
    int now = time->hour * 60 + time->min;
    int start;
    int day = time->wday;

    start = g_backupData.d.schedule[day].hour * 60 + g_backupData.d.schedule[day].minute;
    if (g_backupData.d.schedule[day].hour != 0 && start - 10 <= now && now <= start + 10) {
        return 1;
    }
    if (time->hour != 0) {
        return 0;
    }
    day -= 1;
    if (day == -1) {
        day = 6;
    }
    if (g_backupData.d.schedule[day].hour != 0) {
        start = g_backupData.d.schedule[day].hour * 60 + g_backupData.d.schedule[day].minute;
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
    Backup_CopyToPublished();
    return 1;
}

#include "game/clInputJAMMA.h"

static inline void FrameBackup_Copy(void)
{
    {
        unsigned char version = g_backupData.f.version;
        unsigned int listenSocket = g_backupData.f.listenSocket;
        unsigned int word08 = g_backupData.f.word08;
        unsigned int coinsSeen = g_backupData.f.coinsSeen;
        unsigned int creditsSeen = g_backupData.f.creditsSeen;
        unsigned long long time = g_backupData.f.time;
        unsigned int word20 = g_backupData.f.word20;
        unsigned int word24 = g_backupData.f.word24;
        unsigned short half28 = g_backupData.f.half28;
        unsigned char byte2A = g_backupData.f.packed2A.byte2A;
        unsigned int word2B = g_backupData.f.packed2A.word2B;
        unsigned short half2F = g_backupData.f.packed2A.half2F;
        unsigned char byte31 = g_backupData.f.packed2A.byte31;
        unsigned int steerCalib = g_backupData.f.steerCalib;
        unsigned int posCalib = g_backupData.f.posCalib;
        unsigned int brakeCalib = g_backupData.f.brakeCalib;
        unsigned int accelCalib = g_backupData.f.accelCalib;
        unsigned int word44 = g_backupData.f.word44;
        unsigned int namCamOffsetY = g_backupData.f.namCamOffsetY;
        unsigned int namCamOffsetX = g_backupData.f.namCamOffsetX;
        unsigned short half50 = g_backupData.f.half50;
        unsigned char byte52 = g_backupData.f.packed52.byte52;
        unsigned int word53 = g_backupData.f.packed52.word53;
        unsigned int word57 = g_backupData.f.packed52.word57;
        unsigned int word5B = g_backupData.f.packed52.word5B;
        unsigned short half5F = g_backupData.f.packed52.half5F;
        g_backupShadowCopy.f.version = version;
        g_backupShadowCopy.f.listenSocket = listenSocket;
        g_backupShadowCopy.f.word08 = word08;
        g_backupShadowCopy.f.coinsSeen = coinsSeen;
        g_backupShadowCopy.f.creditsSeen = creditsSeen;
        g_backupShadowCopy.f.time = time;
        g_backupShadowCopy.f.word20 = word20;
        g_backupShadowCopy.f.word24 = word24;
        g_backupShadowCopy.f.half28 = half28;
        g_backupShadowCopy.f.packed2A.byte2A = byte2A;
        g_backupShadowCopy.f.packed2A.word2B = word2B;
        g_backupShadowCopy.f.packed2A.half2F = half2F;
        g_backupShadowCopy.f.packed2A.byte31 = byte31;
        g_backupShadowCopy.f.steerCalib = steerCalib;
        g_backupShadowCopy.f.posCalib = posCalib;
        g_backupShadowCopy.f.brakeCalib = brakeCalib;
        g_backupShadowCopy.f.accelCalib = accelCalib;
        g_backupShadowCopy.f.word44 = word44;
        g_backupShadowCopy.f.namCamOffsetY = namCamOffsetY;
        g_backupShadowCopy.f.namCamOffsetX = namCamOffsetX;
        g_backupShadowCopy.f.half50 = half50;
        g_backupShadowCopy.f.packed52.byte52 = byte52;
        g_backupShadowCopy.f.packed52.word53 = word53;
        g_backupShadowCopy.f.packed52.word57 = word57;
        g_backupShadowCopy.f.packed52.word5B = word5B;
        g_backupShadowCopy.f.packed52.half5F = half5F;
    }
    g_backupShadowCopy.f.block64 = g_backupData.f.block64;
    g_backupShadowCopy.f.block274 = g_backupData.f.block274;
    g_backupShadowCopy.f.block4E0 = g_backupData.f.block4E0;
    g_backupShadowCopy.f.block31E0 = g_backupData.f.block31E0;
}

/* Words 5 and 6 of the operator bits are the accelerator and brake calibration. */
inline void FrameBackup::CaptureCalibration(const unsigned short *bits) {
    this->accelCalib = bits[5];
    this->brakeCalib = bits[6];
}

/* The operator bits and the record's frame block are held in const pointers:
 * the target forms the record's address once for the two calibration stores
 * and the BackupWriteSlot1 argument, and again after the call for the
 * inlined copy (12-25, after the fable thread's const forms; this replaced
 * `#pragma opt_common_subs off`). */
void FrameUpdate(void)
{
    if (g_backupWriteDelay != 0 && --g_backupWriteDelay <= 0) {
        const unsigned short *const bits = (const unsigned short *)g_jvsOperatorBits;
        FrameBackup *const frame = &g_backupData.f;
        frame->CaptureCalibration(bits);
        if (g_backupAvailable != 0 && g_backupBusy == 0) {
            BackupWriteSlot1(0, &g_backupData);
            FrameBackup_Copy();
        }
    }
    if (g_bootCountdownFrames > 0) --g_bootCountdownFrames;
    ++g_frameCounter;
}

/* Commits the operation clock and play-time stats on shutdown. */
void Backup_Shutdown(void)
{
    if (g_backupAvailable != 0) {
        OperationClockState_CommitDelta(&g_operationClock);
        PlayStats_AddTotalPlaySeconds(g_operationClock.deltaSeconds);
        PlayStats_PublishStatsBlockShadow();
        g_backupAvailable = 0;
    }
}

/* ---- GameBoot_Init (GameBoot_Init.cpp before 2026-12-18) ----
 * The boot-time load of the record, 0x8007593C..0x80076370. It prints the
 * same messages as PcbIdToIpAndModify and shares this file's string pool,
 * so it is the same translation unit. Still written against its own view of
 * the record (aggregate copies of the four blocks). */
} /* extern "C" */
#pragma options align=packed
struct BootPair { virtual void key(); unsigned long long value; };
#pragma options align=reset
#pragma options align=packed
struct BootPackedSeven { unsigned int a; unsigned short b; unsigned char c; };
struct BootPackedFourteen { unsigned int a, b, c; unsigned short d; };
#pragma options align=reset
struct BootPayload { unsigned int words[0x84]; };
struct BootHead {
    unsigned char tag;
    int a04, a08, a0c, a10;
    BootPair pair;
    int a20, a24;
    unsigned short a28;
    unsigned char debugDisplay; /* BackupData::debugDisplay */
    BootPackedSeven packed2b;
    int a34, a38, a3c, a40, a44, a48, a4c;
    unsigned short a50;
    unsigned char a52;
    BootPackedFourteen packed53;
    BootPayload payload;
};
struct BootStats { unsigned int words[0x9b]; };
struct BootLarge { unsigned int words[0xb40]; };
struct BootTail { unsigned int words[0xe10]; };
struct BootBackup { BootHead head; BootStats stats; BootLarge large; BootTail tail; };
typedef char BootBackupSizeCheck[sizeof(BootBackup) == 0x6a20 ? 1 : -1];
struct BootDescriptor { unsigned int words[2]; int size, type; };
extern "C" {
BootDescriptor g_backupReadDesc;
/* game/CreditMgr.h declares it with no argument; this unit's call passes one */
void CreditMgr_ResetState(int);
/* triforce/ambackup.h takes (unsigned long, void *, struct BackupConfig *); this unit passes its BootBackup / BootDescriptor views */
int BackupReadConfigured(int, BootBackup *, BootDescriptor *);
}
#define g_backupData (*(BootBackup *)&g_backupData)
#define g_backupShadowCopy (*(BootBackup *)&g_backupShadowCopy)
/* Backup_ClearAll's body once more: calling it (or Backup_ClearBookkeeping
 * after the two calls) changes the register use of the load that follows. */
static inline void ClearBootStats() {
    memset(&g_backupData.stats, 0, 0x26c);
    PlayStats_Clear();
    OperationClockState_CommitDelta(&g_operationClock);
    OperationClockState_Reset(&g_operationClock);
    OperationClockState_StartTick(&g_operationClock);
}
static inline void SnapshotBootBackup() {
    g_backupShadowCopy.head = g_backupData.head;
    g_backupShadowCopy.stats = g_backupData.stats;
    g_backupShadowCopy.large = g_backupData.large;
    g_backupShadowCopy.tail = g_backupData.tail;
}
/* fakematch (byte offset): byte 0x2A is BootHead::debugDisplay. natural: a BootBackup * argument and backup->head.debugDisplay = 0. 12-27, lane 1: that changes the code; so does g_backupData.head.debugDisplay = 0 written in GameBoot_Init (both store through r30, the address kept from earlier, where the target loads g_backupData's address afresh into r4 and passes that same register to BackupWriteSlot1). */
static inline void FinishBootBackup(char *backup) {
    backup[0x2a] = 0;
    if (g_backupAvailable && g_backupBusy == 0) {
        BackupWriteSlot1(0, (BootBackup *)backup);
        SnapshotBootBackup();
    }
}
extern "C" void GameBoot_Init() {
    OperationClockState_Reset(&g_operationClock);
    OperationClockState_StartTick(&g_operationClock);
    g_scheduleGateReload = 1;
    g_scheduleGateValue = 0;
    g_backupWriteDelay = 0;
    g_backupAvailable = 1;
    g_bootCountdownFrames = 0x708;
    g_frameCounter = 0;
    Backup_LoadFromMemoryOrInit();
    Backup_ClearBookkeeping();
    SnapshotBootBackup();
    memcpy(&g_backupReadDesc, "MARIO KART", 8);
    g_backupReadDesc.size = 0x6a20;
    g_backupReadDesc.type = 0x11;
    if (BackupReadConfigured(0, &g_backupData, &g_backupReadDesc) != 0 || g_backupData.head.tag != 15 || g_backupData.head.a08 != 0) {
        Backup_LoadFromMemoryOrInit();
        Backup_ClearHiScores();
        if (g_backupAvailable && g_backupBusy == 0) ClearBootStats();
        if (g_backupAvailable && g_backupBusy == 0) {
            BackupWriteSlot1(0, &g_backupData);
            SnapshotBootBackup();
        }
        CreditMgr_ResetState(1);
        g_backupWriteDelay = 4;
    } else CreditMgr_ResetState(0);
    SnapshotBootBackup();
    PcbIdToIpAndModify(0);
    FinishBootBackup((char *)&g_backupData);
    /* __TIME__ and __DATE__ of the original build. */
    g_buildTime = "20:29:25";
    g_buildDate = "Feb  6 2007";
}
#undef g_backupData
#undef g_backupShadowCopy
