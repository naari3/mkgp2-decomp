/* game/ranklog.cpp (the file name is in its own error strings),
 * 0x800A59F0..0x800A8D34: clRankLog, the per-race stat counters used to pick
 * the player's title after a race, the title check predicates and the
 * name/title lookup. Each counter function takes the tracker singleton
 * (unused) and a display slot that must be the local player's.
 *
 * -inline deferred: the functions are defined in reverse address order. */
#include "game/types/size_t.h"

void *operator new(size_t);
void operator delete(void *) throw();
class clRankLog;

extern "C" {
#include "game/singleton.h"
#ifdef __MWERKS__
#include "libc/stdint.h"
#else
#include <stdint.h>
#endif

/* RankLog / TitleTracker (0x800A5CEC..0x800A8D34): per-race stat counters
 * used to pick the player's title after a race, the title check
 * predicates and the name/title lookup. Each counter method takes the
 * tracker singleton (unused) and a display slot that must be the local
 * player's.
 *
 * The name lookups share the read-only table of 187 bilingual titles.
 */

#include "game/types/RoundInfo.h"

typedef struct KartResult {
    unsigned char pad0[0x1F8];
    int kind;
} KartResult;

extern int g_gameMode;
extern int GetDisplayBufferIndex(void);
extern RoundInfo *RoundResult_GetInstance(void);

extern int RankLog_bss_806D13EC;
extern int RankLog_bss_806D13F0;
extern int g_technicalTitleGrade;
extern int g_raceResult;
extern int g_totalScore;
extern unsigned int lbl_806D1428;
extern unsigned int lbl_806D1450;
extern int g_totalDistance;
extern int g_defeatCount;
extern int g_matchCount;
extern int g_undefeatedStreak;
extern int g_hitCount;
extern int g_perfectCount;
extern int RankLog_bss_806D1434;
extern int g_gpLossCount;
extern int g_specificDefeatCount;
extern int g_ghostDefeatCount;
extern int g_prevRaceScore;
extern int g_gpWinCount;
extern int g_currentRaceScore;
extern unsigned char lbl_806D1420;
extern unsigned char g_allCoursesCleared;
extern int g_totalRaces;
extern const float lbl_806D4DD0;
extern int g_roundCount;
extern int g_prevRaceResult;
extern int g_prevPrevRaceResult;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern int RankLog_data_806CF204;
extern float RankLog_data_806CF208;
extern int RankLog_bss_806D1404;
extern int RankLog_bss_806D1408;
extern int RankLog_bss_806D140C;
extern int g_consecutiveWins;
extern int g_scoreThreshold;
extern int g_playCount;
extern unsigned char RankLog_bss_806D13D0;
extern int g_stagingTitleId;
extern int g_titleParam;
extern int g_nameId;
extern int g_rankingPosition;
extern unsigned char RankLog_bss_806D1448;
extern unsigned char RankLog_bss_806D1449;
extern unsigned char RankLog_InitStartRace_bss_806D144A;
extern int RankLog_data_806CF1F4;
extern int lbl_806CF1F8;
extern int RankLog_bss_806D1424;
extern int RankLog_data_806CF21C;
extern int g_hazardPassCount;
extern int RankLog_data_806CF20C;
extern int g_maxCoins;
extern const float lbl_806D4DD4;

#include "game/types/PlayerData.h"

#include "game/types/RankEntry.h"

extern PlayerData g_playerData;
extern PlayerData RankLog_bss_805D2F40;
extern void PlayerData_IncPlayCount(PlayerData *p);
extern RankEntry *RaceResult_GetRankEntry(int i);
extern void DebugPrintf(const char *fmt, ...);
void DetermineTitle(unsigned char arg);
extern char *RankLog_data_806CF1E8;
extern char lbl_806D4A44[4];
extern char lbl_806D4DD8[5];
extern char lbl_806D4DE0[7];
extern char RankLog_bss_805D311C[0x200];
extern int isJapanese(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void *memset(void *p, int c, unsigned long n);
extern void *Alloc(unsigned long size);
extern void *g_rankLog;

typedef struct TitleEntry {
    int type;
    char *en;
    char *jp;
} TitleEntry;

#include "src/game/RankLog_rodata.inc"

#include "game/types/NameEntry.h"


extern NameEntry RankLog_data_80411B18[38];

typedef unsigned char (*TitleCheckFn)(void);
extern TitleCheckFn RankLog_GpTitleChecks[32];
extern TitleCheckFn RankLog_TaTitleChecks[16];
extern TitleCheckFn RankLog_BtTitleChecks[40];


#include "game/types/OSCalendarTime.h"

#include "game/types/BackupData.h"
extern BackupData g_backupData;
/* Per cup, CC class and round length: score and two floating limits. */
typedef struct TitleTarget {
    signed char score;
    float limitA;
    float limitB;
} TitleTarget;

typedef TitleTarget TargetCup[3][2];

TargetCup RankLog_data_80411458[8] = {
    {
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    {
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    {
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    {
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};

static TargetCup sTimeAttackTargets[8] = {
    {
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    {
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    {
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    {
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};

static TargetCup sBattleTargets[8] = {
    {
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    {
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    {
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    {
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};
extern TitleCheckFn DetermineTitle_data_806CF220[1];
extern TitleCheckFn DetermineTitle_data_806CF224[1];
extern int g_characterId;
extern unsigned char PlayerData_HasReachedRound(PlayerData *p, int a, int b, int c);
extern unsigned char PlayerData_IsCupCleared150(PlayerData *p, int a, int b);
int DetermineNameId(int score, int chara);
unsigned char TitleCheck_NewClearedRecord_Race(void);
unsigned char TaTitle_CheckAllCoursesRecorded(void);
extern long long OSGetTime(void);
extern void OSTicksToCalendarTime(long long t, OSCalendarTime *td);
extern void MemoryManager_TimedFree(void *p);
extern void *TaRecord_GetEntry_Indexed(int a, int b, int c, int d, int e);
extern int wcscmp(const void *a, const void *b);
extern int g_roundIndex;
extern int g_ccClass;
extern int g_consecutiveWinsTier;

void RankLog_InitStartRace(void *self);
int DateTitle_GetMonthSeasonIndex(void);

static inline void SetTitle(int id, int param)
{
    g_stagingTitleId = id;
    g_titleParam = param;
}

static inline unsigned char IsLocalSlot(int slot)
{
    if (slot < 0 && slot > 3) {
        return 0;
    }
    if (g_gameMode != 2) {
        return 1;
    }
    if (slot == GetDisplayBufferIndex()) {
        return 1;
    }
    return 0;
}




























static inline char *NameStr(int name)
{
    if (name < 0 || name >= 0x26) {
        return RankLog_data_806CF1E8;
    }
    if (isJapanese() == 0) {
        return RankLog_data_80411B18[name].en;
    }
    return RankLog_data_80411B18[name].jp;
}


static inline char *TitleStr(int title)
{
    if (title < 0 || title >= 0xBB) {
        return RankLog_data_806CF1E8;
    }
    if (isJapanese() == 0) {
        return RankLog_titleEntries[title].en;
    }
    return RankLog_titleEntries[title].jp;
}








static inline int CurrentNameScore(void)
{
    int j;
    int k;
    int score;
    long i;
    score = 0;
    for (i = 0; i < 2; i++) {
        for (j = 1; j < 9; j++) {
            for (k = 0; k < 8; k++) {
                if (PlayerData_HasReachedRound(&g_playerData, i, j, k) == 1) {
                    score++;
                }
            }
        }
    }
    {
        int cup;
        int variant;

        for (cup = 1; cup < 9; cup++) {
            for (variant = 0; variant < 2; variant++) {
                if (PlayerData_IsCupCleared150(&g_playerData, cup, variant) == 1) {
                    score += 4;
                }
            }
        }
    }
    score += g_playerData.wins;
    return score;
}

static inline int CurrentPlayerNameId(int chara)
{
    return DetermineNameId(CurrentNameScore(), chara);
}







static inline int CupSlot(int cup)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (cup == TitleCheck_CupCleared_rodata_803269AC[i]) {
            return i;
        }
    }
    return 0;
}









extern int g_coinsCollectedBySlot[4];
extern int *fn_8016CB44(void);
extern int g_kartVariant;
extern int GetCoinMilage(PlayerData *p);
extern signed char PlayerData_GetStreak(PlayerData *p);

#include "game/types/Int4.h"





static inline signed char LookupTarget(TargetCup *m)
{
    return m[g_cupId][g_ccClass][g_longRoundFlag].score;
}

static inline int TargetScore(void)
{
    int t;
    int n;

    if (g_gameMode == 0) {
        t = LookupTarget((TargetCup *)RankLog_data_80411458);
    } else if (g_gameMode == 1) {
        t = LookupTarget((TargetCup *)sBattleTargets);
    } else if (g_gameMode == 2) {
        t = LookupTarget((TargetCup *)sTimeAttackTargets);
    } else {
        t = 0;
    }
    n = fn_8016CB44() != 0 ? *fn_8016CB44() : 0;
    return t * n;
}


































#include "game/types/Vec.h"

#include "game/types/KartDriver.h"

extern const float lbl_806D4DC8; /* 0.0 */
extern const float lbl_806D4DCC; /* 0.5 */
extern unsigned char g_raceEnded;
extern int RankLog_data_806CF1F4;  /* previous air state */
extern int lbl_806CF1F8;  /* frames since air-state change, -1 = unset */
extern int RankLog_data_806CF20C;  /* current standstill frames */
extern int g_maxCoins;    /* longest standstill frames */
extern int RankLog_bss_806D13F0;  /* previous section */
extern int g_technicalTitleGrade;
extern unsigned int lbl_806D1450; /* hazard zones touched */
extern int RankLog_data_806CF21C;  /* previous hazard zone */
extern int g_hazardPassCount;
extern unsigned char lbl_806D1420;
extern unsigned int lbl_806D1428;
extern int RankLog_bss_806D1424;
extern void *GetPlayerCarObject(void);
extern unsigned char IsRaceStarted(void);
extern KartDriver *CarObject_GetRenderObj(void *car);
extern float *KartDriver_GetKartRootMtx(void *driver);
extern float KartItem_GetCurrentSpeedWithBonus(void *car);
extern float KartItem_GetMaxSpeedWithBonus(void *car);
extern float KartMovement_GetVelocityMagnitude(KartDriver *obj);
extern void *fn_80190658(void);
extern int ZoneTable_FindContaining(void *zones, Vec *pos);
extern int PointList_FindWithinRadiusXZ(void *zones, Vec *pos);


}

/* clRankLog : teSingleton<clRankLog> (names from the game's RTTI,
 * tools/rtti_classes.py). The compiler emits both vtables, the base list,
 * the RTTI records and the class-name strings. */
template <class T> class teSingleton {
public:
    teSingleton();
    virtual ~teSingleton();
};
extern "C" void *g_rankLog;
template <class T> inline teSingleton<T>::teSingleton() { g_rankLog = this; }
template <> teSingleton<clRankLog>::~teSingleton();

class clRankLog : public teSingleton<clRankLog> {
public:
    virtual ~clRankLog();
};

static inline clRankLog *tracker(void)
{
    return (clRankLog *)SINGLETON_INSTANCE(g_rankLog);
}

extern "C" {
int DateTitle_GetMonthSeasonIndex(void)
{
    OSCalendarTime td;

    OSTicksToCalendarTime(OSGetTime(), &td);
    if (td.hour < 5 || td.hour >= 22) {
        return 13;
    }
    if (td.hour < 10) {
        return 0;
    }
    if (td.hour < 11) {
        return 1;
    }
    if (td.hour < 12) {
        return 2;
    }
    if (td.hour < 13) {
        return 3;
    }
    if (td.hour < 14) {
        return 4;
    }
    if (td.hour < 15) {
        return 5;
    }
    if (td.hour < 16) {
        return 6;
    }
    if (td.hour < 17) {
        return 7;
    }
    if (td.hour < 18) {
        return 8;
    }
    if (td.hour < 19) {
        return 9;
    }
    if (td.hour < 20) {
        return 10;
    }
    if (td.hour < 21) {
        return 11;
    }
    return 12;
}

/* The title checks (TaTitle_CheckAllCoursesRecorded .. DetermineNameId), in
 * a file of their own: under -sym on their .text follows the main file's and
 * the base destructor's. */
#include "src/game/RankLog_titlecheck.inc"

void DetermineTitle(unsigned char mode)
{
    unsigned char skip;
    TitleCheckFn *checks = 0;
    int count = 0;
    TitleCheckFn pre = 0;
    int i;

    if (g_backupData.region == 2 || (g_backupData.region == 1 && g_backupData.cardRw == 0)) {
        g_stagingTitleId = 0;
        g_titleParam = 0;
        g_nameId = 0;
        return;
    }
    g_nameId = CurrentPlayerNameId(g_characterId);
    if (mode == 1) {
        return;
    }
    if (mode != 0) {
        checks = DetermineTitle_data_806CF224;
        count = 1;
    } else {
        switch (g_gameMode) {
        case 0:
            if (g_cupId >= 9) {
                checks = DetermineTitle_data_806CF220;
                count = 1;
            } else {
                checks = RankLog_GpTitleChecks;
                count = 0x20;
                pre = TitleCheck_NewClearedRecord_Race;
            }
            break;
        case 1:
            checks = RankLog_TaTitleChecks;
            count = 0x10;
            pre = TaTitle_CheckAllCoursesRecorded;
            break;
        case 2:
            checks = RankLog_BtTitleChecks;
            count = 0x28;
            break;
        default:
            DebugPrintf("checkRankID error: no match game mode\n");
            break;
        }
    }
    DebugPrintf("Before TitleID is %d", g_stagingTitleId);
    skip = 0;
    if (pre != 0 && pre() == 1 && g_stagingTitleId > 0 && g_stagingTitleId != g_playerData.title) {
        skip = 1;
    }
    DebugPrintf("Extra TitleID is %d", g_stagingTitleId);
    if (checks != 0 && !skip) {
        for (i = 0; i < count; i++) {
            if (checks[i]() == 1 && g_stagingTitleId > 0) {
                g_stagingTitleId += 0x2D;
                if (g_stagingTitleId != g_playerData.title || g_stagingTitleId == 0x42) {
                    DebugPrintf("Fixed TitleID loop No : %d, id : %d\n", i, g_stagingTitleId);
                    break;
                }
            }
        }
    }
    DebugPrintf("Normal TitleID is %d\n", g_stagingTitleId);
}

clRankLog *TitleTracker_GetOrCreateSingleton(void)
{
    if (tracker() == 0) {
        new clRankLog;
    }
    return tracker();
}

int get_title_result(void *self, int *title, int *param, int *name)
{
    if (RankLog_bss_806D13D0 == 0) {
        DetermineTitle(1);
        RankLog_bss_806D13D0 = 1;
    }
    if (g_stagingTitleId > 0) {
        *title = g_stagingTitleId;
        *param = g_titleParam;
        if (name != 0) {
            *name = g_nameId;
        }
        return 1;
    }
    return 0;
}

/* The player-data variant is the five-argument variant expanded in place
 * (both carry the same "Line.719" / "Line.723" messages). The unit is built
 * with -inline noauto, so auto_inline is switched on for this pair only: the
 * original keeps an out-of-line copy of get_title_name as well. */
#pragma auto_inline on
char *get_title_name(void *self, int title, unsigned char count, int unused, int name);

char *get_title_name_global(void *self)
{
    return get_title_name(self, g_playerData.title, g_playerData.titleParam, 0, g_playerData.titleName);
}

char *get_title_name(void *self, int title, unsigned char count, int unused, int name)
{
    int off;
    const TitleEntry *tbl;
    char *tstr;

    if (title < 0 || title >= 0xBB) {
        DebugPrintf("TitleID error %d - game/ranklog.cpp Line.719\n", title);
        return lbl_806D4A44;
    }
    if (name < 0 || name >= 0x26) {
        DebugPrintf("NameID error %d - game/ranklog.cpp Line.723\n", name);
        return lbl_806D4A44;
    }
    tbl = RankLog_titleEntries;
    off = title * (int)sizeof(TitleEntry);
    tstr = TitleStr(title);
    switch (((const TitleEntry *)((const char *)tbl + off))->type) {
    case 0:
        sprintf(RankLog_bss_805D311C, lbl_806D4DD8, tstr, NameStr(name));
        break;
    case 1:
        sprintf(RankLog_bss_805D311C, tstr);
        break;
    case 2:
        sprintf(RankLog_bss_805D311C, lbl_806D4DE0, count, tstr, NameStr(name));
        break;
    default:
        memset(RankLog_bss_805D311C, 0, 0x200);
        DebugPrintf("title name error %d %d %d\n", title, count, name);
        break;
    }
    return RankLog_bss_805D311C;
}
#pragma auto_inline reset

void RankLog_InitStartRace(void *self)
{
    DebugPrintf("clRanklog::initStartRace\n");
    g_raceResult = -1;
    g_totalScore = 0;
    g_playCount = -1;
    RankLog_data_806CF1F4 = -1;
    lbl_806CF1F8 = -1;
    g_totalRaces = 0;
    g_allCoursesCleared = 0;
    RankLog_bss_806D13EC = 0;
    RankLog_bss_806D13F0 = 0;
    g_technicalTitleGrade = -1;
    g_totalDistance = 0;
    g_matchCount = 0;
    g_undefeatedStreak = 0;
    g_defeatCount = 0;
    RankLog_data_806CF204 = -1;
    RankLog_data_806CF208 = lbl_806D4DD4;
    RankLog_bss_806D1404 = 0;
    RankLog_bss_806D1408 = 0;
    RankLog_bss_806D140C = 0;
    lbl_806D1420 = 0;
    RankLog_bss_806D1424 = 0;
    lbl_806D1428 = 0;
    g_currentRaceScore = 0;
    g_prevRaceScore = 0;
    RankLog_bss_806D1434 = 0;
    g_perfectCount = 0;
    g_gpWinCount = 0;
    g_gpLossCount = 0;
    g_specificDefeatCount = 0;
    g_ghostDefeatCount = 0;
    RankLog_data_806CF21C = -1;
    lbl_806D1450 = 0;
    g_hazardPassCount = 0;
    RankLog_data_806CF20C = -1;
    g_maxCoins = -1;
    g_scoreThreshold = -1;
    RankLog_InitStartRace_bss_806D144A = 0;
    g_hitCount = 0;
    RankLog_bss_805D2F40 = g_playerData;
}

void RankLog_Reset(void *self)
{
    DebugPrintf("clRanklog::Reset\n");
    g_roundCount = 0;
    g_prevRaceResult = -1;
    g_prevPrevRaceResult = 0;
    g_raceResult = -1;
    g_consecutiveWins = 0;
    RankLog_bss_806D13D0 = 0;
    g_stagingTitleId = 0;
    g_titleParam = 0;
    g_nameId = 0;
    g_rankingPosition = -1;
    RankLog_bss_806D1448 = 0;
    RankLog_bss_806D1449 = 0;
    RankLog_InitStartRace(self);
}

void TitleStats_ResetRaceStagingState(void *self)
{
    RankLog_bss_806D13D0 = 0;
    g_stagingTitleId = 0;
    g_titleParam = 0;
    g_nameId = 0;
    g_rankingPosition = -1;
    RankLog_bss_806D1448 = 0;
    RankLog_bss_806D1449 = 0;
    RankLog_InitStartRace(self);
}

void TitleTracker_Empty_PreFinalizeHook(void)
{
}

void TitleStats_FinalizeRace_WithRankSnapshot(void)
{
    if (g_totalScore <= 0) {
        g_playCount = 0;
    } else if (g_totalScore <= 3) {
        g_playCount = 1;
    }
    if (RaceResult_GetRankEntry(1) != 0) {
        g_scoreThreshold = RaceResult_GetRankEntry(1)->time;
    }
    DebugPrintf("BeforeRank : %d, Rank : %d\n", g_prevRaceResult, g_raceResult);
    DetermineTitle(0);
}

void TitleStats_FinalizeRace_PlayCountThenTitle(void)
{
    if (g_totalScore <= 0) {
        g_playCount = 0;
    } else if (g_totalScore <= 3) {
        g_playCount = 1;
    }
    DetermineTitle(0);
}

void race_result_handler(void *self, int result)
{
    PlayerData *pd = &g_playerData;

    g_raceResult = result;
    if (result == 0) {
        if (pd->wins < 999) {
            pd->wins++;
        }
        g_consecutiveWins++;
    } else {
        if (pd->losses < 999) {
            pd->losses++;
        }
        g_consecutiveWins = 0;
    }
    g_scoreThreshold = RaceResult_GetRankEntry(1)->time;
    DetermineTitle(0);
}

void Empty_NokoNokoHook(void)
{
}

void TitleStats_CaptureRoundContext(void *self, int v, float f)
{
    RankLog_data_806CF204 = v;
    RankLog_data_806CF208 = f;
    RankLog_bss_806D1404 = g_cupId - 1;
    RankLog_bss_806D1408 = g_longRoundFlag;
    RankLog_bss_806D140C = g_reverseRoundFlag;
}

void PlayerData_RefreshDerivedStats(void)
{
    PlayerData_IncPlayCount(&g_playerData);
}

void RankLog_OnRoundComplete(void)
{
    g_prevPrevRaceResult = g_prevRaceResult;
    g_prevRaceResult = g_raceResult;
    g_roundCount++;
}

void TitleStats_IncTotalRaces(void *self, int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_totalRaces++;
    }
}

void TitleStats_MarkAllCoursesClearedIfDistance(void *self, int slot, float dist)
{
    if (IsLocalSlot(slot) == 1) {
        if (dist >= lbl_806D4DD0) {
            g_allCoursesCleared = 1;
        }
    }
}

void TitleStats_SetEventFlag_806d1420(void *self, int slot)
{
    if (IsLocalSlot(slot) == 1) {
        lbl_806D1420 = 1;
    }
}

void TitleStats_IncCurrentRaceScore(void *self, int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_currentRaceScore++;
    }
}

void RankLog_OnPlayerVictory(void *self, int slot, int kind)
{
    if (IsLocalSlot(slot) == 1) {
        g_prevRaceScore++;
        if (kind == 5) {
            g_gpWinCount++;
        }
    }
}

void RankLog_OnOpponentDefeated(void *self, int slot, int kind)
{
    if (IsLocalSlot(slot) == 1) {
        RankLog_bss_806D1434++;
        if (kind == 5) {
            g_gpLossCount++;
        } else if (kind == 4) {
            g_specificDefeatCount++;
        } else if (kind == 1) {
            g_ghostDefeatCount++;
        }
    }
}

void TitleStats_IncPerfectCount(void *self, int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_perfectCount++;
    }
}

void RankLog_OnHit(void *self, int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_hitCount++;
    }
}

void RankLog_OnMatchEnd(void *self, int slot, const KartResult *a, const KartResult *b)
{
    if (IsLocalSlot(slot) == 1) {
        int ka;
        int kb;
        g_matchCount++;
        ka = a->kind;
        kb = b->kind;
        if (ka != 3 && ka != 9 && (kb == 3 || kb == 9)) {
            g_undefeatedStreak++;
        }
    }
}

void RankLog_OnPlayerDefeated(void *self, int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_defeatCount++;
    }
}

void TitleStats_AccumDistanceCounter(void *self, int slot, unsigned char moving)
{
    if (IsLocalSlot(slot) == 1) {
        if (moving) {
            if (g_totalDistance < 900) {
                g_totalDistance++;
            }
        } else if (g_totalDistance < 900) {
            g_totalDistance = 0;
        }
    }
}

void RankLog_UpdateTechnicalFlag(void *self, int v)
{
    RankLog_bss_806D13EC = v;
    if (v > 0) {
        g_technicalTitleGrade = 2;
    }
}

void TitleTracker_ResetPerRound(void *self, int slot, int newRound)
{
    if (IsLocalSlot(slot) == 1) {
        if (newRound == 1 && RankLog_bss_806D13EC > 0) {
            if (RoundResult_GetInstance()->lapB == RoundResult_GetInstance()->lapA) {
                g_technicalTitleGrade = 0;
            }
        }
        lbl_806D1428 = 0;
        lbl_806D1450 = 0;
    }
}

void RankLog_SetRaceResult(void *self, int slot, void *result, int score)
{
    if (IsLocalSlot(slot) == 1) {
        if (RankLog_bss_806D13EC > 0 && RankLog_bss_806D13EC == RankLog_bss_806D13F0) {
            g_technicalTitleGrade = 1;
        }
        g_raceResult = (int)result;
        g_totalScore = score;
    }
}

void TitleTracker_OnAttract_Stub(void) {}

void TitleTracker_OnRaceStart_Stub(void) {}
}

/* Title-name and title-check table; defined last so that it follows the
 * other .data objects of the unit. */
extern "C" {
extern char lbl_806CF228[];
extern char TitleTracker_data_806CF230[];
extern char __RTTI__13clHitReaction[];
extern char lbl_806CF248[];
extern char __RTTI__15clShadowManager[];
extern char lbl_806D4910[];
extern char lbl_806D4918[];
extern char lbl_806D4920[];
extern char lbl_806D4928[];
extern char lbl_806D4930[];
extern char lbl_806D4938[];
extern char lbl_806D493C[];
extern char lbl_806D4944[];
extern char lbl_806D494C[];
extern char lbl_806D4954[];
extern char lbl_806D495C[];
extern char lbl_806D4964[];
extern char lbl_806D496C[];
extern char lbl_806D4974[];
extern char lbl_806D497C[];
extern char lbl_806D4984[];
extern char lbl_806D498C[];
extern char lbl_806D4994[];
extern char lbl_806D499C[];
extern char lbl_806D49A4[];
extern char lbl_806D49AC[];
extern char lbl_806D49B4[];
extern char lbl_806D49BC[];
extern char lbl_806D49C4[];
extern char lbl_806D49CC[];
extern char lbl_806D49D4[];
extern char lbl_806D49DC[];
extern char lbl_806D49E4[];
extern char lbl_806D49EC[];
extern char lbl_806D49F4[];
extern char lbl_806D49FC[];
extern char lbl_806D4A04[];
extern char lbl_806D4A0C[];
extern char lbl_806D4A14[];
extern char lbl_806D4A1C[];
extern char lbl_806D4A24[];
extern char lbl_806D4A2C[];
extern char lbl_806D4A34[];
extern char lbl_806D4A3C[];
NameEntry RankLog_data_80411B18[38] = {
    { (char *)&data_80411B18_rodata_80324F94, (char *)&lbl_806D4910 },
    { (char *)&data_80411B18_rodata_80324FA0, (char *)&lbl_80324FAC },
    { (char *)&data_80411B18_rodata_80324FB8, (char *)&lbl_806D4918 },
    { (char *)&data_80411B18_rodata_80324FC4, (char *)&lbl_806D4920 },
    { (char *)&data_80411B18_rodata_80324FD0, (char *)&lbl_806D4928 },
    { (char *)&lbl_806D4930, (char *)&lbl_806D4938 },
    { (char *)&lbl_806D493C, (char *)&lbl_806D4944 },
    { (char *)&data_80411B18_rodata_80324FDC, (char *)&lbl_806D494C },
    { (char *)&data_80411B18_rodata_80324FE8, (char *)&lbl_806D4954 },
    { (char *)&data_80411B18_rodata_80324FF4, (char *)&lbl_806D495C },
    { (char *)&data_80411B18_rodata_80325000, (char *)&lbl_806D4964 },
    { (char *)&data_80411B18_rodata_8032500C, (char *)&lbl_806D496C },
    { (char *)&lbl_806D4974, (char *)&lbl_806D497C },
    { (char *)&data_80411B18_rodata_80325018, (char *)&lbl_806D4984 },
    { (char *)&data_80411B18_rodata_80325024, (char *)&lbl_806D498C },
    { (char *)&data_80411B18_rodata_80325030, (char *)&lbl_806D4994 },
    { (char *)&data_80411B18_rodata_8032503C, (char *)&lbl_80325048 },
    { (char *)&lbl_806D499C, (char *)&lbl_806D49A4 },
    { (char *)&data_80411B18_rodata_80325054, (char *)&lbl_806D49AC },
    { (char *)&data_80411B18_rodata_80325060, (char *)&lbl_8032506C },
    { (char *)&data_80411B18_rodata_80325078, (char *)&lbl_806D49B4 },
    { (char *)&lbl_806D49BC, (char *)&lbl_806D49C4 },
    { (char *)&lbl_806D49CC, (char *)&lbl_80325084 },
    { (char *)&lbl_806D49D4, (char *)&lbl_806D49DC },
    { (char *)&lbl_806D49E4, (char *)&lbl_806D49EC },
    { (char *)&lbl_806D49F4, (char *)&lbl_806D49FC },
    { (char *)&lbl_806D4A04, (char *)&lbl_80325090 },
    { (char *)&data_80411B18_rodata_8032509C, (char *)&lbl_803250A8 },
    { (char *)&lbl_806D4A0C, (char *)&lbl_806D4A14 },
    { (char *)&lbl_806D4A1C, (char *)&lbl_803250B4 },
    { (char *)&lbl_806D4A24, (char *)&lbl_803250C0 },
    { (char *)&lbl_806D4A2C, (char *)&lbl_803250CC },
    { (char *)&data_80411B18_rodata_803250D8, (char *)&lbl_806D4A34 },
    { (char *)&data_80411B18_rodata_803250E4, (char *)&lbl_803250F0 },
    { (char *)&data_80411B18_rodata_803250FC, (char *)&lbl_80325108 },
    { (char *)&data_80411B18_rodata_80325114, (char *)&lbl_80325120 },
    { (char *)&data_80411B18_rodata_8032512C, (char *)&lbl_806D4A3C },
    { (char *)&data_80411B18_rodata_80325138, (char *)&lbl_80325144 }
};
/* The title checks DetermineTitle runs, per game mode. */
TitleCheckFn RankLog_GpTitleChecks[32] = {
    TitleCheck_FirstPlayEver, CheckTitle_OriginalKartCoinMilage, TitleCheck_BattleWinsMilestone, TitleCheck_UndefeatedStreak15,
    fn_800A8438, TitleCheck_ThreePerfects, TitleCheck_HazardPasses, TitleCheck_AllCoursesCleared,
    TitleCheck_SecondPlay, TitleCheck_FiftyRaces, TitleCheck_PrevScoreZero, TitleCheck_SixSpecificDefeats,
    TitleCheck_NoMatchesNoDefeats, TitleCheck_Distance900, TitleCheck_TenGpWinsNoLoss, TitleCheck_SixGhostDefeats,
    TitleCheck_HeavyLossWithWin, TitleCheck_Coins180, TitleCheck_WinAfterNonWin, TitleCheck_ScoreUpLowRank,
    TitleCheck_SevenHits, TitleCheck_ScoreOverQuarterTarget, TitleCheck_TechGrade0, TitleCheck_TechGrade1,
    TitleCheck_TechGradeMax_NoLoss, TitleCheck_AllRecordsCleared, TitleCheck_ConsecutiveWinsTier, TitleCheck_RankingPosition,
    TitleCheck_FirstPlayToday_TA, TitleCheck_MidpointMilestone, TitleCheck_CupCleared, TitleCheck_AlwaysFalse
};
TitleCheckFn RankLog_TaTitleChecks[16] = {
    TitleCheck_FirstPlayEver, TitleCheck_NewClearedCountStep, CheckTitle_OriginalKartCoinMilage, TitleCheck_BattleWinsMilestone,
    TitleCheck_HazardPasses, TitleCheck_AllCoursesCleared, TitleCheck_SecondPlay, TitleCheck_FiftyRaces,
    TitleCheck_Distance900, TitleCheck_TechGrade0, TitleCheck_TechGrade1, TitleCheck_TechGradeMax_NoLoss,
    TitleCheck_AllRecordsCleared, TitleCheck_ConsecutiveWinsTier, TitleCheck_FirstPlayToday_TA, TitleCheck_AlwaysFalse
};
TitleCheckFn RankLog_BtTitleChecks[40] = {
    TitleCheck_FirstPlayEver, TitleCheck_ThreeWinsNoLoss, TitleCheck_NewLossWithTitle2E, TitleCheck_WinsMilestone,
    TitleCheck_ConsecutiveWins, TitleCheck_WinAfterTwoNonWins, TitleCheck_TotalPlaysMilestone, CheckTitle_OriginalKartCoinMilage,
    TitleCheck_BattleWinsMilestone, TitleCheck_UndefeatedStreak15, fn_800A8438, TitleCheck_ThreePerfects,
    TitleCheck_HazardPasses, TitleCheck_AllCoursesCleared, TitleCheck_SecondPlay, TitleCheck_FiftyRaces,
    TitleCheck_PrevScoreZero, TitleCheck_SixSpecificDefeats, TitleCheck_NoMatchesNoDefeats, TitleCheck_Distance900,
    TitleCheck_TenGpWinsNoLoss, TitleCheck_SixGhostDefeats, TitleCheck_HeavyLossWithWin, TitleCheck_Coins180,
    TitleCheck_WinAfterNonWin, CheckTitle_EnhancedKartTA, TitleCheck_ScoreUpLowRank, TitleCheck_SevenHits,
    TitleCheck_ScoreOverQuarterTarget, TitleCheck_TechGrade0, TitleCheck_TechGrade1, TitleCheck_TechGradeMax_NoLoss,
    TitleCheck_AllRecordsCleared, TitleCheck_ConsecutiveWinsTier, TitleCheck_RankingPosition, TitleCheck_FirstPlayToday_TA,
    TitleCheck_FirstResult, TitleCheck_MidpointMilestone, TitleCheck_CupCleared, TitleCheck_AlwaysFalse
};
}

/* teSingleton<clRankLog>::~teSingleton, generated right after ~clRankLog;
 * in a file of its own so that under -sym on its .text follows the main
 * file's (docs/notes/rtti_classes.md). */
#include "src/game/RankLog_singleton.inc"

clRankLog::~clRankLog() {}

extern "C" {
void RankLog_UpdatePerFrame(void)
{
    int section;
    int air;
    void *car;
    float speed;
    float maxSpeed;
    void *zones;

    car = GetPlayerCarObject();
    if (car == 0) {
        return;
    }
    if (IsRaceStarted() != 1) {
        return;
    }
    if (g_raceEnded != 0) {
        return;
    }
    air = CarObject_GetRenderObj(car)->airState;
    section = CarObject_GetRenderObj(car)->coins;
    float *m = KartDriver_GetKartRootMtx(CarObject_GetRenderObj(car));
    Vec pos = {0.0f, 0.0f, 0.0f};
    pos.x = m[3];
    pos.y = m[7];
    pos.z = m[11];
    speed = KartItem_GetCurrentSpeedWithBonus(car);
    maxSpeed = KartItem_GetMaxSpeedWithBonus(car);
    if (lbl_806CF1F8 == -1) {
        RankLog_data_806CF1F4 = air;
        lbl_806CF1F8 = 0;
        return;
    }
    if (RankLog_data_806CF1F4 != air) {
        if ((RankLog_data_806CF1F4 != 0 && air == 0) || (RankLog_data_806CF1F4 == 0 && air != 0)) {
            lbl_806CF1F8 = 0;
        }
    }
    if (lbl_806D4DC8 == KartMovement_GetVelocityMagnitude(CarObject_GetRenderObj(car)) && air == 0) {
        RankLog_data_806CF20C++;
        if (RankLog_data_806CF20C > g_maxCoins) {
            g_maxCoins = RankLog_data_806CF20C;
        }
    } else {
        RankLog_data_806CF20C = 0;
    }
    RankLog_data_806CF1F4 = air;
    if (lbl_806CF1F8 < 60) {
        lbl_806CF1F8++;
    }
    if (RankLog_bss_806D13F0 != section) {
        if (g_technicalTitleGrade == 2) {
            g_technicalTitleGrade = -1;
        }
        RankLog_bss_806D13F0 = section;
    }
    zones = fn_80190658();
    if (zones != 0) {
        int idx = ZoneTable_FindContaining(zones, &pos);
        if (idx >= 0) {
            if (speed < lbl_806D4DCC * maxSpeed) {
                lbl_806D1450 |= 1 << idx;
            }
        } else if (RankLog_data_806CF21C >= 0 && !(lbl_806D1450 & (1 << RankLog_data_806CF21C))) {
            lbl_806D1450 |= 1 << RankLog_data_806CF21C;
            g_hazardPassCount++;
        }
        RankLog_data_806CF21C = idx;
    }
    zones = fn_8016CB44();
    if (zones != 0 && lbl_806D1420 != 0) {
        int idx = PointList_FindWithinRadiusXZ(zones, &pos);
        if (idx >= 0 && !(lbl_806D1428 & (1 << idx))) {
            lbl_806D1428 |= 1 << idx;
            RankLog_bss_806D1424++;
        }
        lbl_806D1420 = 0;
    }
}
}
