/* ---- Backup.c ---- */
/* The backup record (g_backupData, published as g_backupShadowCopy)
 * @ 0x80073F6C..0x8007593C: the PCB id to IP address table lookups, factory defaults, publishing, the card capture
 * stamp, the time attack records, the clear commands of the test mode, the
 * operation clock, the opening-hours gate, the per-frame delayed write and
 * the shutdown commit. g_backupData is the BackupRecord union of
 * game/BackupShadowCopy.h: BackupData plus the two views the copy routines
 * read it through. */
#pragma use_lmw_stmw on

#include "game/Backup_GetMinutesSinceBoot_private.h"
#include "game/types/CoinCounters.h"
#include "game/types/HiScoreName.h"
#include "game/types/OperationClockState.h"
#include "game/types/PlayStats.h"

#include "game/types/PcbIpEntry.h"

extern const char lbl_80310DE0[]; /* string pool */
extern PcbIpEntry g_pcbIpTable[4];
extern void DebugPrintf(const char *fmt, ...);
extern int acModifyMyIPaddr(unsigned int ip, unsigned int mask);
extern unsigned int AcSock_InetAddr(unsigned int ip);

typedef unsigned short wchar;

extern int g_ccClass;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern int g_taLastInsertedRank; /* last inserted rank */
extern const float lbl_806D2EB0; /* 0.0f */
extern const float lbl_806D2EB4; /* 599.999f */
extern const wchar *g_defaultHiScoreNames[9];
extern const int Backup_ClearHiScores_rodata_8031128C[9];
extern OperationClockState g_operationClock;
extern unsigned char g_scheduleGateReload;
extern unsigned char g_scheduleGateValue;

extern void AmCoin_GetStats(CoinCounters *out);
extern void *memset(void *dst, int c, unsigned long n);
extern unsigned int wcslen(const wchar *s);
extern void PlayStats_Clear(void);
extern void PlayStats_AddTotalPlaySeconds(unsigned int);
extern void PlayStats_PublishStatsBlockShadow(void);
extern void OperationClockState_CommitDelta(OperationClockState *state);
extern void OperationClockState_RefreshCurrent(OperationClockState *state);
extern void OperationClockState_Reset(OperationClockState *state);
extern void OperationClockState_StartTick(OperationClockState *state);
extern unsigned char PcbSync_AlwaysZero_Stub(void);
extern unsigned char ServiceValue_Get(void);
extern void ServiceValue_Set(int);
extern unsigned char ServiceEnable_Get(void);

/* Applies the IP address of PCB `id` (0: this cabinet) to the network
 * interface. */
int PcbIdToIpAndModify(int id)
{
    const char *strings = lbl_80310DE0;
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
    DebugPrintf(strings + 0x4D0, g_pcbIpTable[id - 1].ip);
    result = acModifyMyIPaddr(g_pcbIpTable[id - 1].ip, 0xFFFFFF00);
    DebugPrintf(strings + 0x500, id, result, g_pcbIpTable[id - 1].ip);
    if (result == 0) {
        DebugPrintf(strings + 0x540);
    }
    if (result == -1) {
        DebugPrintf(strings + 0x560);
    }
    if (result == -2) {
        DebugPrintf(strings + 0x58C);
    }
    if (result == -3) {
        DebugPrintf(strings + 0x5E4);
    }
    if (result == -4) {
        DebugPrintf(strings + 0x620);
    }
    if (result == -6) {
        DebugPrintf(strings + 0x64C);
    }
    DebugPrintf(strings + 0x688, result);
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
    unsigned int ip;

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
        g_backupData.d.b26 = 1;
    } else if (g_backupData.d.region == 1) {
        g_backupData.d.cardRw = 1;
        g_backupData.d.cardRwAvailable = 1;
        g_backupData.d.coin = 0;
        g_backupData.d.b26 = 1;
    } else {
        g_backupData.d.cardRw = 0;
        g_backupData.d.cardRwAvailable = 0;
        g_backupData.d.coin = 0;
        g_backupData.d.b28 = 1;
        g_backupData.d.b26 = 0;
    }

    g_backupData.d.b2B = 0x60;
    g_backupData.d.volume = 0x0C;
    g_backupData.d.effectsVolume = 0x08;
    g_backupData.d.soundMode = 0x78;
    g_backupData.d.b2F = 0x55;
    g_backupData.d.soundOption = 0x3F;
    g_backupData.d.streamVolume = 0x3F;
    g_backupData.d.steerCalib = 0x7FFF;
    g_backupData.d.posCalib = 0x1FF;
    g_backupData.d.accelCalib = 0;
    g_backupData.d.brakeCalib = 0;
    g_backupData.d.itemButton2000 = 1;
    g_backupData.d.itemButton400 = 1;
    g_backupData.d.namCamOffsetY = 0x0C;
    g_backupData.d.namCamOffsetX = -0x10;
    g_backupData.d.freeVs2P = 0;
    g_backupData.d.freeVs3P = 0;
    g_backupData.d.freeVs4P = 0;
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
    g_backupData.d.captured = 0;
    g_backupData.d.printCount = 0;
    g_backupData.d.receiptTest = 0;

    AmCoin_GetStats(&coins);
    g_backupData.d.coinsSeen = coins.totalCoins;
    g_backupData.d.creditsSeen = coins.serviceCredits;
    g_backupData.d.version = 0x0F;
    g_backupData.d.w08 = 0;
    g_backupData.d.id = -1;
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

unsigned char Backup_GetMinutesSinceBoot(unsigned int threshold)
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
    *(OSCalendarTime *)&g_backupData.d.savedAt = calendar;
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        BackupWriteSlot1(0, &g_backupData);
        Backup_CopyToPublished();
    }
}

void *TaRecord_GetEntry_Indexed(int index, int cc, int cup, int longRound, int reverse) {
    if (cc == 0) return 0;
    if (cc < 0 || cc >= 3) return 0;
    if (cup < 0 || cup >= 9) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return &g_backupData.d.names[cc - 1][cup][longRound][reverse][index];
}

void *TaRecord_GetEntry_Current(int index) {
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    if (cc == 0) return 0;
    if (cc < 0 || cc >= 3) return 0;
    if (cup < 0 || cup >= 9) return 0;
    if (longRound < 0 || longRound >= 2) return 0;
    if (reverse < 0 || reverse >= 2) return 0;
    if (index < 0 || index >= 10) return 0;
    return &g_backupData.d.names[cc - 1][cup][longRound][reverse][index];
}

float TaRecord_GetTime_Indexed(int index, int cc, int cup, int longRound, int reverse) {
    if (cc == 0) return lbl_806D2EB0;
    if (cc < 0 || cc >= 3) return lbl_806D2EB0;
    if (cup < 0 || cup >= 9) return lbl_806D2EB0;
    if (longRound < 0 || longRound >= 2) return lbl_806D2EB0;
    if (reverse < 0 || reverse >= 2) return lbl_806D2EB0;
    if (index < 0 || index >= 10) return lbl_806D2EB0;
    return g_backupData.d.times[cc - 1][cup][longRound][reverse][index];
}

float TaRecord_GetTime_Current(int index) {
    int cc = g_ccClass;
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int reverse = g_reverseRoundFlag;
    if (cc == 0) return lbl_806D2EB0;
    if (cc < 0 || cc >= 3) return lbl_806D2EB0;
    if (cup < 0 || cup >= 9) return lbl_806D2EB0;
    if (longRound < 0 || longRound >= 2) return lbl_806D2EB0;
    if (reverse < 0 || reverse >= 2) return lbl_806D2EB0;
    if (index < 0 || index >= 10) return lbl_806D2EB0;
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
    if (cc == 0) return -1;
    if (cls < 0 || cls >= 2) return -1;
    if (cup < 0 || cup >= 9) return -1;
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
    memset(g_backupData.d.stats, 0, sizeof(g_backupData.d.stats));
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
                        times[rank] = lbl_806D2EB4;
                        if (rank < 10) {
                            HiScoreName *rec = &names[rank];
                            rec->name[0] = 0;
                            rec->name[1] = 0;
                            rec->name[2] = 0;
                            rec->name[3] = 0;
                            rec->name[4] = 0;
                            rec->name[5] = 0;
                            for (c = 0; c < wcslen(g_defaultHiScoreNames[course]) && c < 5; c++) {
                                rec->name[c] = g_defaultHiScoreNames[course][c];
                            }
                            rec->kart = Backup_ClearHiScores_rodata_8031128C[course];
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
        memset(g_backupData.d.stats, 0, sizeof(g_backupData.d.stats));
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
    unsigned int seconds = ((PlayStats *)g_backupData.d.stats)->totalPlaySeconds;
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
        g_scheduleGateValue = ServiceValue_Get();
        g_scheduleGateReload = 0;
    }
    if (ServiceEnable_Get() && g_scheduleGateValue != 1) {
        OSTicksToCalendarTime(OSGetTime(), &time);
        ServiceValue_Set(in_window(&time));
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

extern unsigned char g_jvsOperatorBits[];
extern int g_backupWriteDelay, g_bootCountdownFrames, g_frameCounter;

static inline void FrameBackup_Copy(void)
{
    {
        unsigned char byte00 = g_backupData.f.byte00;
        unsigned int word04 = g_backupData.f.word04;
        unsigned int word08 = g_backupData.f.word08;
        unsigned int word0C = g_backupData.f.word0C;
        unsigned int word10 = g_backupData.f.word10;
        unsigned long long qw18 = g_backupData.f.qw18;
        unsigned int word20 = g_backupData.f.word20;
        unsigned int word24 = g_backupData.f.word24;
        unsigned short half28 = g_backupData.f.half28;
        unsigned char byte2A = g_backupData.f.packed2A.byte2A;
        unsigned int word2B = g_backupData.f.packed2A.word2B;
        unsigned short half2F = g_backupData.f.packed2A.half2F;
        unsigned char byte31 = g_backupData.f.packed2A.byte31;
        unsigned int word34 = g_backupData.f.word34;
        unsigned int word38 = g_backupData.f.word38;
        unsigned int word3C = g_backupData.f.word3C;
        unsigned int word40 = g_backupData.f.word40;
        unsigned int word44 = g_backupData.f.word44;
        unsigned int word48 = g_backupData.f.word48;
        unsigned int word4C = g_backupData.f.word4C;
        unsigned short half50 = g_backupData.f.half50;
        unsigned char byte52 = g_backupData.f.packed52.byte52;
        unsigned int word53 = g_backupData.f.packed52.word53;
        unsigned int word57 = g_backupData.f.packed52.word57;
        unsigned int word5B = g_backupData.f.packed52.word5B;
        unsigned short half5F = g_backupData.f.packed52.half5F;
        g_backupShadowCopy.f.byte00 = byte00;
        g_backupShadowCopy.f.word04 = word04;
        g_backupShadowCopy.f.word08 = word08;
        g_backupShadowCopy.f.word0C = word0C;
        g_backupShadowCopy.f.word10 = word10;
        g_backupShadowCopy.f.qw18 = qw18;
        g_backupShadowCopy.f.word20 = word20;
        g_backupShadowCopy.f.word24 = word24;
        g_backupShadowCopy.f.half28 = half28;
        g_backupShadowCopy.f.packed2A.byte2A = byte2A;
        g_backupShadowCopy.f.packed2A.word2B = word2B;
        g_backupShadowCopy.f.packed2A.half2F = half2F;
        g_backupShadowCopy.f.packed2A.byte31 = byte31;
        g_backupShadowCopy.f.word34 = word34;
        g_backupShadowCopy.f.word38 = word38;
        g_backupShadowCopy.f.word3C = word3C;
        g_backupShadowCopy.f.word40 = word40;
        g_backupShadowCopy.f.word44 = word44;
        g_backupShadowCopy.f.word48 = word48;
        g_backupShadowCopy.f.word4C = word4C;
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

static inline void FrameBackup_CaptureCalibration(struct FrameBackup *backup,
                                                 const unsigned short *bits)
{
    backup->word40 = bits[5];
    backup->word3C = bits[6];
}

#pragma push
#pragma opt_common_subs off
void FrameUpdate(void)
{
    if (g_backupWriteDelay != 0 && --g_backupWriteDelay <= 0) {
        FrameBackup_CaptureCalibration(&g_backupData.f, (const unsigned short *)g_jvsOperatorBits);
        if (g_backupAvailable != 0 && g_backupBusy == 0) {
            BackupWriteSlot1(0, &g_backupData);
            FrameBackup_Copy();
        }
    }
    if (g_bootCountdownFrames > 0) --g_bootCountdownFrames;
    ++g_frameCounter;
}
#pragma pop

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
