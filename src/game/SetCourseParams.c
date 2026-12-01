#include "game/types/text_word.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Race context unit, .text 0x8009BAC4..0x8009DD64: race/rank/kart-slot
 * accessors, course table getters, SetCourseParams, the player-data
 * wrappers, the cold reset, the RaceContext class (ctor / dtor / singleton)
 * and the static constructor of the driver array.
 * One TU: it owns the .bss pool 0x805AC600..0x805D2AA8, and
 * RaceFlow_ResetState_FullColdInit / RaceContext_InitDefaults reach several
 * pool objects off one section anchor (`addi r5, r30, 0x6348`), which MWCC
 * only does in the unit that defines them. Merged from 14 over-split files;
 * each part keeps its own local views of the pool behind #define/#undef
 * renames (tools/extab_user_renames.json maps X_pN back to X). */

/* .bss pool, in address order. Defined in C++ mode: C orders pooled .bss by
 * first use, C++ by definition. */
typedef struct RaceKartSlot {
    int driverId;               /* 0x00 */
    int charId;                 /* 0x04 */
    int field8;                 /* 0x08 */
    int fieldC;                 /* 0x0C */
    int kartVariant;            /* 0x10 */
    unsigned char items[3];     /* 0x14 */
    unsigned char pad17;
} RaceKartSlot;

C_REGION_END
#pragma cplusplus on
extern "C" {
RaceKartSlot SetCourseParams_bss_805AC600[8];
unsigned char KartDriverArray_StaticCtor_bss_805AC6C0[0xC];     /* global-object registration node */
unsigned char SetCourseParams_bss_805AC6CC[0x5E00];  /* driver array */
unsigned char SetCourseParams_bss_805B24CC[0xA0];    /* rank rows [2][5], 0x10 each */
unsigned char RaceResult_StoreLatest_bss_805B256C[0x14];    /* latest result */
unsigned char SetCourseParams_bss_805B2580[0x20000]; /* four 0x8000 banks */
unsigned char g_playerData[0x1DC];
unsigned char SetCourseParams_bss_805D275C[0x1DC];
unsigned char RaceSlot_ResetAll_bss_805D2938[0x10];    /* per-slot counters (written 8 wide) */
unsigned char SetCourseParams_bss_805D2948[0x160];   /* 8 rank slots, 0x2C each */
}
#pragma cplusplus off
C_REGION_BEGIN

/* ==== RaceSys_8009BAC4.c ==== */
#define RankSlot RankSlot_p1
#define g_courseVariantIdx g_courseVariantIdx_p1
#define g_cupId g_cupId_p1
#define g_currentSceneState g_currentSceneState_p1
#define g_gameMode g_gameMode_p1
#define g_isPcbHost g_isPcbHost_p1
#define g_kartVariant g_kartVariant_p1
#define g_localPcbRole g_localPcbRole_p1
#define g_longRoundFlag g_longRoundFlag_p1
#define g_raceFrameCounterLo2digits g_raceFrameCounterLo2digits_p1
#define TaMode_GetDemoCameraBookend_data_8040DE94 lbl_8040DE94_p1
#define lbl_806D12AD lbl_806D12AD_p1
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p1
#define lbl_806D4790 lbl_806D4790_p1
#define lbl_806D4794 lbl_806D4794_p1
#define SetCourseParams_bss_805D2948 ((RankSlot *)SetCourseParams_bss_805D2948)
#pragma exceptions off
#pragma use_lmw_stmw off
/* Race/session accessors and setters (0x8009BAC4..0x8009BD04). */

typedef struct RankSlot {
    unsigned char active;
    unsigned char pad1;
    unsigned short count;
    unsigned char pad4[0xC];
    int target;
    int source;
    unsigned char flag18;
    unsigned char flag19;
    unsigned char pad1A[2];
    int timer;
    float value20;
    float value24;
    unsigned char enabled;
    unsigned char pad29[3];
} RankSlot;

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_currentSceneState;
extern int g_gameMode;
extern int g_raceFrameCounterLo2digits;
extern unsigned char lbl_806D12AD;
extern int g_kartVariant;
extern int g_localPcbRole;
extern signed char g_isPcbHost;
extern int SetCourseParams_bss_806D12D8;
extern unsigned char TaMode_GetDemoCameraBookend_data_8040DE94[];

extern const float lbl_806D4790;
extern const float lbl_806D4794;

int Input_IsItemButtonPressed(int buttons)
{
    if ((g_currentSceneState == 4 || g_currentSceneState == 5) && (buttons & 0x2000)) {
        return 1;
    }
    if (buttons & 0xC000) {
        return 1;
    }
    return 0;
}

int BattleRoulette_TickAndGetCounter(void)
{
    if (g_gameMode == 2) {
        g_raceFrameCounterLo2digits++;
    }
    return g_raceFrameCounterLo2digits;
}

void SetCardVolumeFlagByte(unsigned char v)
{
    lbl_806D12AD = v;
}

void SetKartVariant(int v)
{
    g_kartVariant = v;
}

int PcbRole_PromoteToClientConfirmed(int arg)
{
    if (g_localPcbRole < 2 || g_localPcbRole > 4) {
        return 0;
    }
    g_localPcbRole = 5;
    return arg;
}

void SetLocalPcbRole(int role)
{
    g_localPcbRole = role;
    g_isPcbHost = role == 1;
}

void SetSyncTarget(int v)
{
    g_currentSceneState = v;
}

void ItemUse_ResetAllKartUseSlots(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        RankSlot *s = &SetCourseParams_bss_805D2948[i];
        s->active = 0;
        s->count = 0;
        s->target = -1;
        s->source = -1;
        s->flag18 = 0;
        s->flag19 = 0;
        s->timer = 0;
        s->value20 = lbl_806D4790;
        s->value24 = lbl_806D4790;
        s->enabled = 1;
    }
    SetCourseParams_bss_806D12D8 = 0;
}

RankSlot *RankSlot_GetByIndex(int i)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    return &SetCourseParams_bss_805D2948[i];
}
#undef RankSlot
#undef g_courseVariantIdx
#undef g_cupId
#undef g_currentSceneState
#undef g_gameMode
#undef g_isPcbHost
#undef g_kartVariant
#undef g_localPcbRole
#undef g_longRoundFlag
#undef g_raceFrameCounterLo2digits
#undef TaMode_GetDemoCameraBookend_data_8040DE94
#undef lbl_806D12AD
#undef SetCourseParams_bss_806D12D8
#undef lbl_806D4790
#undef lbl_806D4794
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off

/* ==== RankSlot_AppendOrUpdate.c ==== */
#define RankSlot RankSlot_p2
#define RankSlotTime RankSlotTime_p2
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p2
#define SetCourseParams_bss_805D2948 ((RankSlot *)SetCourseParams_bss_805D2948)
#pragma exceptions on
#pragma use_lmw_stmw off
typedef struct RankSlotTime {
    unsigned short v[5];
} RankSlotTime;

typedef struct RankSlot {
    unsigned char kart;
    unsigned char pad01;
    unsigned short time[6];
    unsigned char pad0e[2];
    int field10;
    int field14;
    unsigned char field18;
    unsigned char field19;
    unsigned char pad1a[2];
    int field1c;
    float field20;
    float field24;
    unsigned char field28;
    unsigned char pad29[3];
} RankSlot;

extern int SetCourseParams_bss_806D12D8;

int RankSlot_AppendOrUpdate(unsigned char kart, int a1, int a2, RankSlotTime *time,
                            unsigned char b18, unsigned char b19, int a1c, unsigned char b28,
                            float f20, float f24, int index)
{
    int slot = SetCourseParams_bss_806D12D8;
    RankSlot *p;

    if (index > -1) {
        slot = index;
    }
    if (slot >= 8) {
        return -1;
    }
    p = &SetCourseParams_bss_805D2948[slot];
    SetCourseParams_bss_806D12D8 = slot + 1;
    p->kart = kart;
    p->field10 = a1;
    p->field14 = a2;
    p->field18 = b18;
    p->field19 = b19;
    p->field1c = a1c;
    p->field20 = f20;
    p->field24 = f24;
    p->field28 = b28;
    if (time == 0) {
        p->time[0] = 0;
    } else {
        p->time[0] = time->v[0];
        p->time[1] = time->v[1];
        p->time[2] = time->v[2];
        p->time[3] = time->v[3];
        p->time[4] = time->v[4];
        p->time[5] = 0;
    }
    return slot;
}
#undef RankSlot
#undef RankSlotTime
#undef SetCourseParams_bss_806D12D8
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off

/* ==== VSMode_SeedRandomItemSequence.c ==== */
#define KartSlot KartSlot_p3
#define KartSlot_Set KartSlot_Set_p3
#define rand rand_p3
#define SetCourseParams_bss_805AC600 ((KartSlot *)SetCourseParams_bss_805AC600)
#pragma exceptions on
#pragma use_lmw_stmw off
/* VSMode_SeedRandomItemSequence (0x8009BDC0): fill `count` consecutive kart
 * slots starting at `slot` with CPU drivers (driverId 6) whose characters are
 * drawn at random without repetition from the 13 selectable characters;
 * `exclude` (the player's character) is never drawn. Returns the next slot. */

extern int rand(void);

typedef struct KartSlot {
    int driverId;           /* 0x00 */
    int charId;             /* 0x04 */
    int field8;             /* 0x08 */
    int fieldC;             /* 0x0C */
    int kartVariant;        /* 0x10 */
    unsigned char items[3]; /* 0x14 */
    unsigned char pad17;
} KartSlot;

static inline void KartSlot_Set(int i, int driver, int chr)
{
    if (i < 0 || i >= 8 || chr < 0 || chr >= 15) {
        return;
    }
    SetCourseParams_bss_805AC600[i].driverId = driver;
    SetCourseParams_bss_805AC600[i].charId = chr;
    SetCourseParams_bss_805AC600[i].field8 = 1;
    SetCourseParams_bss_805AC600[i].fieldC = 0;
    SetCourseParams_bss_805AC600[i].kartVariant = 0;
}

#pragma use_lmw_stmw on
int VSMode_SeedRandomItemSequence(int slot, int exclude, int count)
{
    unsigned char used[13];
    int i;
    int chr;

    for (i = 0; i < 13; i++) {
        used[i] = 0;
    }
    used[exclude] = 1;
    for (i = 0; i < count; i++) {
        do {
            chr = rand() % 13;
        } while (used[chr]);
        used[chr] = 1;
        KartSlot_Set(slot, 6, chr);
        slot++;
    }
    return slot;
}
#pragma use_lmw_stmw off
#undef KartSlot
#undef KartSlot_Set
#undef rand
#undef SetCourseParams_bss_805AC600
#pragma cplusplus off

/* ==== RaceData_8009BEF4.c ==== */
#define CharacterData CharacterData_p4
#define CourseData CourseData_p4
#define CourseDir CourseDir_p4
#define DisplayState DisplayState_p4
#define GetStartPositionPtr GetStartPositionPtr_p4
#define RankEntry RankEntry_p4
#define Vec3f Vec3f_p4
#define g_ccClass g_ccClass_p4
#define g_characterDataTable g_characterDataTable_p4
#define g_courseScene3D g_courseScene3D_p4
#define g_courseVariantIdx g_courseVariantIdx_p4
#define g_cupId g_cupId_p4
#define g_gameMode g_gameMode_p4
#define g_longRoundFlag g_longRoundFlag_p4
#define g_raceStarted g_raceStarted_p4
#define g_reverseRoundFlag g_reverseRoundFlag_p4
#define g_timerModeEnabled g_timerModeEnabled_p4
#define SetCourseParams_rodata_80320604 lbl_80320604_p4
#define RaceScene_GetPerspFovyForCup_data_80401118 lbl_80401118_p4
#define GetCoinSpawnTable_data_8040B218 lbl_8040B218_p4
#define DebugOverlay_GetCupLabel_data_8040B318 lbl_8040B318_p4
#define SetCourseParams_data_8040B90C lbl_8040B90C_p4
#define lbl_80598A60 lbl_80598A60_p4
#define DebugOverlay_GetLongRoundLabel_data_806CF100 lbl_806CF100_p4
#define SetCourseParams_bss_806D1278 lbl_806D1278_p4
#define SetCourseParams_bss_806D1280 lbl_806D1280_p4
#define lbl_806D46CC lbl_806D46CC_p4
#define lbl_806D46D4 lbl_806D46D4_p4
#define lbl_806D46DC lbl_806D46DC_p4
#define lbl_806D4790 lbl_806D4790_p4
#define SetCourseParams_bss_805B2580 ((unsigned char *)SetCourseParams_bss_805B2580)
#define RaceResult_StoreLatest_bss_805B256C (*(RankEntry *)RaceResult_StoreLatest_bss_805B256C)
#define SetCourseParams_bss_805B24CC ((RankEntry (*)[5])SetCourseParams_bss_805B24CC)
#define SetCourseParams_bss_805AC6CC ((unsigned char *)SetCourseParams_bss_805AC6CC)
#define RaceSlot_ResetAll_bss_805D2938 ((int *)RaceSlot_ResetAll_bss_805D2938)
#pragma exceptions off
#pragma use_lmw_stmw off
/* --- owned .data 0x8040E1C4..0x8040E450 (tools/own_data.py) --- */
extern char lbl_806D46CC[];
extern char lbl_806D46D4[];
extern char lbl_806D46DC[];
extern const unsigned int SetCourseParams_rodata_80320604[6];
#pragma force_active on
void *DebugOverlay_GetDaytimeLabel_data_8040E1C4[163] = {
    (void *)&lbl_806D46CC,
    (void *)&lbl_806D46D4,
    (void *)&lbl_806D46DC,
    (void *)&SetCourseParams_rodata_80320604,
    (void *)TEXT_WORD('E', 'R', 'R', 'O'),
    (void *)TEXT_WORD('R', '!', ' ', 'N'),
    (void *)TEXT_WORD('o', ' ', 's', 't'),
    (void *)TEXT_WORD('a', 'g', 'e', ' '),
    (void *)TEXT_WORD('n', 'u', 'm', 'b'),
    (void *)TEXT_WORD('e', 'r', '.', 0),
    (void *)TEXT_WORD('E', 'R', 'R', 'O'),
    (void *)TEXT_WORD('R', '!', ' ', 'N'),
    (void *)TEXT_WORD('o', ' ', 's', 't'),
    (void *)TEXT_WORD('a', 'g', 'e', ' '),
    (void *)TEXT_WORD('t', 'y', 'p', 'e'),
    (void *)TEXT_WORD('.', 0, 0, 0),
    (void *)0x2B,
    (void *)0x2D,
    (void *)0x39,
    (void *)0x2B,
    (void *)0x5D,
    (void *)0x39,
    (void *)0x2D,
    (void *)0x5C,
    (void *)0x73,
    (void *)0x5D,
    (void *)0x5B,
    (void *)0x71,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x73,
    (void *)0x71,
    (void *)0x3C,
    (void *)0x39,
    (void *)0x5B,
    (void *)0x4E,
    (void *)0x3D,
    (void *)0x4E,
    (void *)0x3E,
    (void *)0x8,
    (void *)0x22,
    (void *)0x2B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3E,
    (void *)0x22,
    (void *)0x1B,
    (void *)0x3D,
    (void *)0x2D,
    (void *)0x5C,
    (void *)0x2B,
    (void *)0x32,
    (void *)0x69,
    (void *)0x46,
    (void *)0x50,
    (void *)0x40,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x69,
    (void *)0x40,
    (void *)0x6C,
    (void *)0x39,
    (void *)0x5B,
    (void *)0x4A,
    (void *)0x31,
    (void *)0x2E,
    (void *)0x32,
    (void *)0x1A,
    (void *)0x46,
    (void *)0x50,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x31,
    (void *)0x1A,
    (void *)0x19,
    (void *)0x2B,
    (void *)0x39,
    (void *)0x32,
    (void *)0x72,
    (void *)0x4E,
    (void *)0x46,
    (void *)0x72,
    (void *)0x54,
    (void *)0x8,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x72,
    (void *)0x54,
    (void *)0x1C,
    (void *)0x3D,
    (void *)0x2D,
    (void *)0x5C,
    (void *)0x17,
    (void *)0x17,
    (void *)0x17,
    (void *)0x8,
    (void *)0x8,
    (void *)0x8,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F,
    (void *)0x3D,
    (void *)0x3E,
    (void *)0x3F
};
#pragma force_active reset
/* Race/course data accessors (0x8009BEF4..0x8009CBFC): display buffers,
 * race result ranking, the per-course data table (SetCourseParams_data_8040B90C, indexed
 * [cup][longRound], with per-reverse and per-variant sub-arrays), kart
 * slots and debug overlay labels. */

#include "game/types/Vec3f.h"

#include "game/types/RankEntry.h"

typedef struct CourseDir {
    void *finishLine;           /* 0x00 */
    Vec3f *startPos;            /* 0x04 */
    float startYaw;             /* 0x08 */
    void *bgmPath;              /* 0x0C */
    void *model[4];             /* 0x10 */
    void *modelTimer[4];        /* 0x20 */
    void *objectTable[4];       /* 0x30 */
    void *bgm[4];               /* 0x40 */
    void *unk50[4];             /* 0x50 */
    void *collision[4];         /* 0x60 */
} CourseDir;

typedef struct CourseData {
    void *unk0;                 /* 0x000 */
    void *jointNames[4];        /* 0x004 */
    void *collisionBin[4];      /* 0x014 */
    CourseDir dir[2];           /* 0x024 */
    void *variantTable[4];      /* 0x104 */
} CourseData;

typedef RaceKartSlot KartSlot;

#include "game/types/CharacterData.h"

typedef struct DisplayState {
    unsigned char pad[0x21];
    signed char bufferIndex;
} DisplayState;

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_reverseRoundFlag;
extern int g_timerModeEnabled;
extern int g_ccClass;
extern int g_gameMode;
extern unsigned char g_raceStarted;
extern void *g_courseScene3D;
extern void *SetCourseParams_bss_806D1278;
extern void *SetCourseParams_bss_806D1280;
extern const float lbl_806D4790;

extern DisplayState lbl_80598A60;

extern CourseData SetCourseParams_data_8040B90C[][2];
extern void *GetCoinSpawnTable_data_8040B218[][2][2][2];

extern unsigned char RaceScene_GetPerspFovyForCup_data_80401118[];
extern CharacterData g_characterDataTable[15];
extern void *DebugOverlay_GetLongRoundLabel_data_806CF100[2];
extern void *DebugOverlay_GetCupLabel_data_8040B318[17];

void *GetDisplayContext(int i)
{
    if (i < 0 || i > 3) {
        return 0;
    }
    return SetCourseParams_bss_805B2580 + (i << 15);
}

int GetDisplayBufferIndex(void)
{
    return lbl_80598A60.bufferIndex - 1;
}

void SetRaceResultLatestPtr(void *p)
{
    SetCourseParams_bss_806D1280 = p;
}

void RaceResult_StoreLatest(int a, int b, float score, float time)
{
    RaceResult_StoreLatest_bss_805B256C.a = a;
    RaceResult_StoreLatest_bss_805B256C.b = b;
    RaceResult_StoreLatest_bss_805B256C.score = score;
    RaceResult_StoreLatest_bss_805B256C.time = time;
}

RankEntry *RaceResult_GetRankEntry(int i)
{
    if (i < 0 || i >= 5) {
        return 0;
    }
    return &SetCourseParams_bss_805B24CC[g_longRoundFlag][i];
}

int RaceResult_InsertSortedRank(int a, int b, float score, float time)
{
    RankEntry *e;
    int off;
    int i;
    int j;

    off = g_longRoundFlag * 0x50;
    e = (RankEntry *)((unsigned char *)SetCourseParams_bss_805B24CC + off);

    for (i = 0; i < 5; i++) {
        if (lbl_806D4790 == e[i].time || time <= e[i].time) {
            break;
        }
    }
    if (i >= 5) {
        return -1;
    }
    if (i != 4) {
        for (j = 4; j > i; j--) {
            e[j].a = e[j - 1].a;
            e[j].b = e[j - 1].b;
            e[j].score = e[j - 1].score;
            e[j].time = e[j - 1].time;
        }
    }
    e[i].a = a;
    {
        unsigned char *u = (unsigned char *)SetCourseParams_bss_805B24CC;
        RankEntry *t;

        u += off;
        t = (RankEntry *)u + i;
        t->b = b;
        t->score = score;
        t->time = time;
    }
    return i;
}

void *GetRaceContextPtr(void)
{
    return SetCourseParams_bss_805AC6CC;
}

void SetPlayerCarObject(void *p)
{
    SetCourseParams_bss_806D1278 = p;
}

void *GetPlayerCarObject(void)
{
    return SetCourseParams_bss_806D1278;
}

void SetCourseScene3D(void *p)
{
    g_courseScene3D = p;
}

void *GetCourseScene3D(void)
{
    return g_courseScene3D;
}

void SetRaceStartFlag(unsigned char v)
{
    if (g_cupId < 0) {
        return;
    }
    if (g_longRoundFlag < 0) {
        return;
    }
    g_raceStarted = v;
}

int IsRaceStarted(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_raceStarted;
}

void *GetCourseBgmFilePath(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].bgmPath;
}

void *GetCoinSpawnTable(void)
{
    int cup = g_cupId - 1;
    int cc = g_ccClass == 2;
    int lr = g_longRoundFlag;
    int rev = g_reverseRoundFlag;

    if (cup < 0) {
        return 0;
    }
    if (lr < 0) {
        return 0;
    }
    if (rev < 0) {
        return 0;
    }
    if (cc < 0) {
        return 0;
    }
    if (g_gameMode == 1) {
        return GetCoinSpawnTable_data_8040B218[cup][lr][rev][cc];
    }
    return GetCoinSpawnTable_data_8040B218[cup][lr][rev][0];
}

void *GetCourseBgmEntry(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].bgm[g_courseVariantIdx];
}

void *CourseVariantTableLookup(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].variantTable[g_courseVariantIdx];
}

void *GetFinishLineSegment(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].finishLine;
}

void *GetCourseModelFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_timerModeEnabled == 0) {
        return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].model[g_courseVariantIdx];
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].modelTimer[g_courseVariantIdx];
}

void *GetCourseObjectTable(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].objectTable[g_courseVariantIdx];
}

void *GetCollisionFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].collision[g_courseVariantIdx];
}

void *GetJointNameTable(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].jointNames[g_courseVariantIdx];
}

void *GetCollisionBinFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].collisionBin[g_courseVariantIdx];
}

float GetCourseStartYaw(void)
{
    if (g_cupId < 0) {
        return lbl_806D4790;
    }
    if (g_longRoundFlag < 0) {
        return lbl_806D4790;
    }
    return SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].startYaw;
}

static inline Vec3f *GetStartPositionPtr(int i)
{
    if (i < 0) {
        return 0;
    }
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return &SetCourseParams_data_8040B90C[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].startPos[i];
}

int GetStartPosition(int i, float *x, float *y, float *z)
{
    Vec3f *p = GetStartPositionPtr(i);

    if (p == 0) {
        return 0;
    }
    if (x != 0) {
        *x = p->x;
    }
    if (y != 0) {
        *y = p->y;
    }
    if (z != 0) {
        *z = p->z;
    }
    return 1;
}

int GetKartStartSlot(int driver)
{
    int i;

    if (driver <= -1 || driver >= 6) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (driver == SetCourseParams_bss_805AC600[i].driverId) {
            return i;
        }
    }
    return -1;
}

void *GetKartModelNameEntry(int chara, int kart)
{
    int k;

    if (chara < 0 || chara >= 15) {
        return 0;
    }
    k = kart;
    if (kart == -1) {
        k = 0;
    }
    if (kart == 3) {
        k = 2;
    }
    return RaceScene_GetPerspFovyForCup_data_80401118 + k * 0x9C + chara * 0xC;
}

void *GetCharacterName(int i)
{
    if (i < 0 || i >= 15) {
        return 0;
    }
    return g_characterDataTable[i].name;
}

CharacterData *GetCharacterDataEntry(int i)
{
    if (i < 0 || i >= 15) {
        return 0;
    }
    return &g_characterDataTable[i];
}

int GetKartSlotCharId(int i)
{
    if (i < 0 || i >= 8) {
        return -1;
    }
    return SetCourseParams_bss_805AC600[i].charId;
}

int RaceSlot_GetDriverId(int i)
{
    if (i < 0 || i >= 8) {
        return -1;
    }
    return SetCourseParams_bss_805AC600[i].driverId;
}

int GetKartSlotKartVariant(int i)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    return SetCourseParams_bss_805AC600[i].kartVariant;
}

int RaceSlot_SetDriverPtr(int i, int v)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    SetCourseParams_bss_805AC600[i].kartVariant = v;
    return 1;
}

int RaceSlot_SetItemSlotByte(int i, int slot, unsigned char v)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    if (slot < 0 || slot >= 3) {
        return 0;
    }
    SetCourseParams_bss_805AC600[i].items[slot] = v;
    return 1;
}

int RaceSlot_InitSlot(int i, int driver, int chara, int f8, int fc)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    if (driver < 0 || driver >= 8) {
        return 0;
    }
    if (chara < 0 || chara >= 15) {
        return 0;
    }
    SetCourseParams_bss_805AC600[i].driverId = driver;
    SetCourseParams_bss_805AC600[i].charId = chara;
    SetCourseParams_bss_805AC600[i].field8 = f8;
    SetCourseParams_bss_805AC600[i].fieldC = fc;
    SetCourseParams_bss_805AC600[i].kartVariant = 0;
    return 1;
}

void RaceSlot_ResetAll(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        SetCourseParams_bss_805AC600[i].driverId = -1;
        SetCourseParams_bss_805AC600[i].charId = -1;
        SetCourseParams_bss_805AC600[i].field8 = 1;
        SetCourseParams_bss_805AC600[i].items[0] = 0x24;
        SetCourseParams_bss_805AC600[i].items[1] = 0x25;
        SetCourseParams_bss_805AC600[i].items[2] = 0x26;
        SetCourseParams_bss_805AC600[i].kartVariant = 0;
        RaceSlot_ResetAll_bss_805D2938[i] = 0;
    }
}

int IsTimerModeEnabled(void)
{
    return g_timerModeEnabled;
}

int SetTimerModeEnabled(int v)
{
    g_timerModeEnabled = v;
    return 1;
}

void *DebugOverlay_GetDaytimeLabel(int i)
{
    if (i <= -1) {
        i = g_courseVariantIdx;
    }
    if (i >= 4) {
        return 0;
    }
    return DebugOverlay_GetDaytimeLabel_data_8040E1C4[i];
}

void *DebugOverlay_GetLongRoundLabel(int i)
{
    if (i <= -1) {
        i = g_longRoundFlag;
    }
    if (i >= 2) {
        return 0;
    }
    return DebugOverlay_GetLongRoundLabel_data_806CF100[i];
}

void *DebugOverlay_GetCupLabel(int i)
{
    if (i <= -1) {
        i = g_cupId;
    }
    if (i >= 17) {
        return 0;
    }
    return DebugOverlay_GetCupLabel_data_8040B318[i];
}

void SetReverseRoundFlag(int v)
{
    g_reverseRoundFlag = v;
}
#undef CharacterData
#undef CourseData
#undef CourseDir
#undef DisplayState
#undef GetStartPositionPtr
#undef RankEntry
#undef Vec3f
#undef g_ccClass
#undef g_characterDataTable
#undef g_courseScene3D
#undef g_courseVariantIdx
#undef g_cupId
#undef g_gameMode
#undef g_longRoundFlag
#undef g_raceStarted
#undef g_reverseRoundFlag
#undef g_timerModeEnabled
#undef SetCourseParams_rodata_80320604
#undef RaceScene_GetPerspFovyForCup_data_80401118
#undef GetCoinSpawnTable_data_8040B218
#undef DebugOverlay_GetCupLabel_data_8040B318
#undef SetCourseParams_data_8040B90C
#undef lbl_80598A60
#undef DebugOverlay_GetLongRoundLabel_data_806CF100
#undef SetCourseParams_bss_806D1278
#undef SetCourseParams_bss_806D1280
#undef lbl_806D46CC
#undef lbl_806D46D4
#undef lbl_806D46DC
#undef lbl_806D4790
#undef SetCourseParams_bss_805AC6CC
#undef SetCourseParams_bss_805B24CC
#undef RaceResult_StoreLatest_bss_805B256C
#undef SetCourseParams_bss_805B2580
#undef RaceSlot_ResetAll_bss_805D2938
#pragma cplusplus off

/* ==== SetCourseParams.c ==== */
C_REGION_END
#pragma cplusplus on
#define KartSlot KartSlot_p5
#define LapEntry LapEntry_p5
#define LapExtra LapExtra_p5
#define RankSlot RankSlot_p5
#define ResetRankSlot ResetRankSlot_p5
#define g_courseVariantIdx g_courseVariantIdx_p5
#define g_cupId g_cupId_p5
#define g_longRoundFlag g_longRoundFlag_p5
#define g_raceStarted g_raceStarted_p5
#define g_reverseRoundFlag g_reverseRoundFlag_p5
#define SetCourseParams_data_806CF10C lbl_806CF10C_p5
#define SetCourseParams_bss_806D1258 lbl_806D1258_p5
#define SetCourseParams_bss_806D1280 lbl_806D1280_p5
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p5
#define lbl_806D4790 lbl_806D4790_p5
#define lbl_806D4798 lbl_806D4798_p5
#define SetCourseParams_bss_805AC600 ((KartSlot *)SetCourseParams_bss_805AC600)
#define KartDriverArray_StaticCtor_bss_805AC6C0 ((unsigned char *)KartDriverArray_StaticCtor_bss_805AC6C0)
#define SetCourseParams_bss_805AC6CC ((unsigned char *)SetCourseParams_bss_805AC6CC)
#define SetCourseParams_bss_805B24CC ((LapEntry *)SetCourseParams_bss_805B24CC)
#define RaceResult_StoreLatest_bss_805B256C (*(volatile struct LapExtra *)RaceResult_StoreLatest_bss_805B256C)
#define SetCourseParams_bss_805B2580 ((unsigned char *)SetCourseParams_bss_805B2580)
#define g_playerData ((unsigned char *)g_playerData)
#define SetCourseParams_bss_805D275C ((unsigned char *)SetCourseParams_bss_805D275C)
#define RaceSlot_ResetAll_bss_805D2938 ((int *)RaceSlot_ResetAll_bss_805D2938)
#define SetCourseParams_bss_805D2948 ((RankSlot *)SetCourseParams_bss_805D2948)
#pragma exceptions on
#pragma use_lmw_stmw off
/* SetCourseParams (0x8009CBFC): select cup/round/variant and reset the
 * per-race kart, lap and rank slots.
 *
 * The target addresses these .bss objects pooled off one base. Compiled as
 * C++ (-lang=c++, extern "C" names) MWCC lays uninitialized globals out in
 * definition order, which matches; as C it uses first-use order.
 */

extern "C" {
typedef RaceKartSlot KartSlot;

typedef struct LapEntry {
    int a;
    int b;
    float c;
    float d;
} LapEntry;

struct LapExtra {
    LapEntry e;
    int f10;
};

typedef struct RankSlot {
    unsigned char active;
    unsigned char pad1;
    unsigned short count;
    unsigned char pad4[0xC];
    int target;
    int source;
    unsigned char flag18;
    unsigned char flag19;
    unsigned char pad1A[2];
    int timer;
    float value20;
    float value24;
    unsigned char enabled;
    unsigned char pad29[3];
} RankSlot;

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_reverseRoundFlag;
extern unsigned char g_raceStarted;
extern volatile unsigned char SetCourseParams_bss_806D1258;
extern int SetCourseParams_data_806CF10C;
extern volatile int SetCourseParams_bss_806D1280;
extern int SetCourseParams_bss_806D12D8;
extern volatile const float lbl_806D4790;
extern volatile const float lbl_806D4798;

static inline void ResetRankSlot(RankSlot *slot, float zero, int enabled)
{
    slot->active = 0;
    slot->count = 0;
    slot->target = -1;
    slot->source = -1;
    slot->flag18 = 0;
    slot->flag19 = 0;
    slot->timer = 0;
    slot->value20 = zero;
    slot->value24 = zero;
    slot->enabled = enabled;
}


static inline void ResetCourseRanks(RankSlot *rank, float zero, int enabled)
{
    int i;
    for (i = 0; i < 8; ++i) {
        ResetRankSlot(&rank[i], zero, enabled);
    }
    SetCourseParams_bss_806D12D8 = 0;
}

#pragma push
/* fakematch (permuter): preserve the registers and ordered loads used by the lap reset.
 * natural: initialize each lap to zero and 1000.0f and reset the rank entries. */
#pragma opt_dead_assignments off
/* fakematch (permuter): share the loop index with the following lap reset.
 * natural: reset the eight kart slots with a local index. */
static inline void ResetCourseKarts(int cup, int longRound, int variant, int reverse, int &i)
{
    g_cupId = cup;
    g_longRoundFlag = longRound;
    g_courseVariantIdx = variant;
    g_reverseRoundFlag = reverse;
    for (i = 0; i < 8; ++i) {
        SetCourseParams_bss_805AC600[i].driverId = -1;
        SetCourseParams_bss_805AC600[i].charId = -1;
        SetCourseParams_bss_805AC600[i].field8 = 1;
        SetCourseParams_bss_805AC600[i].items[0] = 0x24;
        SetCourseParams_bss_805AC600[i].items[1] = 0x25;
        SetCourseParams_bss_805AC600[i].items[2] = 0x26;
        SetCourseParams_bss_805AC600[i].kartVariant = 0;
#ifdef __MWERKS__
        RaceSlot_ResetAll_bss_805D2938[i] = 0;
#else
        /* This eight-word clear crosses from the four counters into the
         * first four words of the adjacent rank table in the game image. */
        unsigned char *counter = i < 4
            ? (unsigned char *)RaceSlot_ResetAll_bss_805D2938 + 4 * i
            : (unsigned char *)SetCourseParams_bss_805D2948 + 4 * (i - 4);
        for (int byte = 0; byte < 4; ++byte) {
            counter[byte] = 0;
        }
#endif
    }
    /* fakematch: the target reloads both globals after the slot loop;
     * natural code: if (g_cupId >= 0 && g_longRoundFlag >= 0) */
    if (*(volatile int *)&g_cupId >= 0 && *(volatile int *)&g_longRoundFlag >= 0) {
        g_raceStarted = 0;
    }
}

int SetCourseParams(int cup, int longRound, int variant, int reverse)
{
    int i;

    if (cup < 0 || cup >= 17) {
        return 0;
    }
    if (longRound < 0 || longRound >= 2) {
        return 0;
    }
    ResetCourseKarts(cup, longRound, variant, reverse, i);
    SetCourseParams_data_806CF10C = 0;
    if (!SetCourseParams_bss_806D1258) {
        RankSlot *rank = SetCourseParams_bss_805D2948;
        volatile LapEntry *lap = SetCourseParams_bss_805B24CC;
        float limit, zero;
        int enabled = 1;

        lap[0].a = 0;
        zero = lbl_806D4790;
        lap[0].b = 0;
        limit = lbl_806D4798;
        lap[0].c = zero;
        lap[0].d = limit;
        for (i = 1; i < 5; ++i) {
            lap[i].a = 0;
            lap[i].b = 0;
            lap[i].c = zero;
            lap[i].d = limit;
        }
        for (i = 5; i < 10; i++) {
            lap[i].a = 0;
            lap[i].b = enabled;
            lap[i].c = zero;
            lap[i].d = limit;
        }
        RaceResult_StoreLatest_bss_805B256C.e.a = 0;
        RaceResult_StoreLatest_bss_805B256C.e.b = 0;
        RaceResult_StoreLatest_bss_805B256C.e.c = zero;
        RaceResult_StoreLatest_bss_805B256C.e.d = limit;
        SetCourseParams_bss_806D1280 = 4;
        SetCourseParams_bss_806D1258 = enabled;
        ResetCourseRanks(rank, zero, enabled);
    }
    return 1;
}

static inline void ResetDefaultLap(volatile LapEntry *lap, int enabled, float zero, float limit)
{
    lap->a = 0;
    lap->b = enabled;
    lap->c = zero;
    lap->d = limit;
}

/* The constructor inlines the default course reset. Its lap loads and rank
 * stores use a different register order from the parameterized entry point. */
static inline void SetDefaultCourseParameters(void)
{
    int i;

    ResetCourseKarts(1, 0, 0, 0, i);
    SetCourseParams_data_806CF10C = 0;
    if (!SetCourseParams_bss_806D1258) {
        volatile LapEntry *lap = SetCourseParams_bss_805B24CC;
        RankSlot *rank = SetCourseParams_bss_805D2948;
        float zero, limit;
        int enabled = 1;

        lap[0].a = 0;
        zero = lbl_806D4790;
        lap[0].b = 0;
        limit = lbl_806D4798;
        lap[0].c = zero;
        lap[0].d = limit;
        for (i = 1; i < 5; ++i) {
            ResetDefaultLap(&lap[i], 0, zero, limit);
        }
        for (i = 5; i < 10; i++) {
            ResetDefaultLap(&lap[i], enabled, zero, limit);
        }
        ResetDefaultLap(&RaceResult_StoreLatest_bss_805B256C.e, 0, zero, limit);
        SetCourseParams_bss_806D1280 = 4;
        SetCourseParams_bss_806D1258 = enabled;
        ResetCourseRanks(rank, zero, 1);
    }
}

}
#undef KartSlot
#undef LapEntry
#undef LapExtra
#undef RankSlot
#pragma pop

#undef ResetRankSlot
#undef g_courseVariantIdx
#undef g_cupId
#undef g_longRoundFlag
#undef g_raceStarted
#undef g_reverseRoundFlag
#undef SetCourseParams_data_806CF10C
#undef SetCourseParams_bss_806D1258
#undef SetCourseParams_bss_806D1280
#undef SetCourseParams_bss_806D12D8
#undef lbl_806D4790
#undef lbl_806D4798
#undef g_playerData
#undef SetCourseParams_bss_805AC600
#undef KartDriverArray_StaticCtor_bss_805AC6C0
#undef SetCourseParams_bss_805AC6CC
#undef SetCourseParams_bss_805B24CC
#undef RaceResult_StoreLatest_bss_805B256C
#undef SetCourseParams_bss_805B2580
#undef SetCourseParams_bss_805D275C
#undef RaceSlot_ResetAll_bss_805D2938
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off
C_REGION_BEGIN

/* ==== PlayerData_ApplyItemUnlockById.c ==== */
#define fn_801D5F74 fn_801D5F74_p6
#define g_playerData ((unsigned char *)g_playerData)
#pragma exceptions on
#pragma use_lmw_stmw off
extern void fn_801D5F74(void *playerData, int id, int value);

void PlayerData_ApplyItemUnlockById(int id)
{
    fn_801D5F74(g_playerData, id, 1);
}
#undef fn_801D5F74
#undef g_playerData
#pragma cplusplus off

/* ==== PlayerData_GetUnlockedItemIdByIndex_U8.c ==== */
#define PlayerData_ResolveUnlockedIdByIndex PlayerData_ResolveUnlockedIdByIndex_p7
#define g_playerData ((unsigned char *)g_playerData)
#pragma exceptions on
#pragma use_lmw_stmw off
extern int PlayerData_ResolveUnlockedIdByIndex(void *playerData, int index);

unsigned char PlayerData_GetUnlockedItemIdByIndex_U8(int index)
{
    return PlayerData_ResolveUnlockedIdByIndex(g_playerData, index);
}
#undef PlayerData_ResolveUnlockedIdByIndex
#undef g_playerData
#pragma cplusplus off

/* ==== PlayerData_ResetForFlow.c ==== */
#define fn_801D7610 fn_801D7610_p8
#define memset memset_p8
#define g_playerData ((unsigned char *)g_playerData)
#pragma exceptions on
#pragma use_lmw_stmw off
extern void *memset(void *, int, unsigned long);
extern void fn_801D7610(void *playerData, int flag);

void PlayerData_ResetForFlow(void)
{
    memset(g_playerData, 0, 0x1DC);
    fn_801D7610(g_playerData, 1);
}
#undef fn_801D7610
#undef memset
#undef g_playerData
#pragma cplusplus off

/* ==== RaceFlow_ResetState_FullColdInit.c ==== */
#define KartSlot KartSlot_p9
#define RaceEntries_Reset RaceEntries_Reset_p9
#define RaceEntry RaceEntry_p9
#define RaceEntry_Init RaceEntry_Init_p9
#define RankRow RankRow_p9
#define fn_8018CC64 fn_8018CC64_p9
#define fn_801D7610 fn_801D7610_p9
#define g_ccClass g_ccClass_p9
#define g_consecutiveWinsTier g_consecutiveWinsTier_p9
#define g_courseVariantIdx g_courseVariantIdx_p9
#define g_cupId g_cupId_p9
#define g_currentSceneState g_currentSceneState_p9
#define g_finalLapCoinJumpEnabled g_finalLapCoinJumpEnabled_p9
#define g_isCommHost g_isCommHost_p9
#define g_isPcbHost g_isPcbHost_p9
#define g_localPcbRole g_localPcbRole_p9
#define g_longRoundFlag g_longRoundFlag_p9
#define g_namCamFlag g_namCamFlag_p9
#define g_nonFirstFinishFlag g_nonFirstFinishFlag_p9
#define g_raceStarted g_raceStarted_p9
#define g_reverseRoundFlag g_reverseRoundFlag_p9
#define SetCourseParams_data_806CF10C lbl_806CF10C_p9
#define SetCourseParams_bss_806D1258 lbl_806D1258_p9
#define SetCourseParams_bss_806D1280 lbl_806D1280_p9
#define lbl_806D12AD lbl_806D12AD_p9
#define lbl_806D12AE lbl_806D12AE_p9
#define lbl_806D12AF lbl_806D12AF_p9
#define lbl_806D12B0 lbl_806D12B0_p9
#define lbl_806D12C0 lbl_806D12C0_p9
#define SetCourseParams_bss_806D12D8 lbl_806D12D8_p9
#define lbl_806D12E4 lbl_806D12E4_p9
#define lbl_806D4790 lbl_806D4790_p9
#define lbl_806D4798 lbl_806D4798_p9
#define memset memset_p9
#define SetCourseParams_bss_805AC600 ((KartSlot *)SetCourseParams_bss_805AC600)
#define SetCourseParams_bss_805D2948 ((RaceEntry *)SetCourseParams_bss_805D2948)
#define RaceSlot_ResetAll_bss_805D2938 ((int *)RaceSlot_ResetAll_bss_805D2938)
#define SetCourseParams_bss_805B24CC ((RankRow *)SetCourseParams_bss_805B24CC)
#define RaceResult_StoreLatest_bss_805B256C (*(volatile RankRow *)RaceResult_StoreLatest_bss_805B256C)
#define g_playerData ((unsigned char *)g_playerData)
#pragma exceptions on
#pragma use_lmw_stmw off
/* RaceFlow_ResetState_FullColdInit (0x8009D07C): cold reset of the race
 * flow state. Clears player data, eight race entries, kart slots and flow
 * flags; on the first call it also resets the ranking table.
 *
 * These objects share the .bss pool defined in SetCourseParams.c. Keep a
 * byte-addressed view because the eight score stores at pool+0x26338
 * extend into the first race entry at pool+0x26348. A four-element score
 * member indexed eight times would exceed that member's bounds.
 *
 */

typedef struct KartSlot {
    int character;      /* 0x00 */
    int variant;        /* 0x04 */
    int active;         /* 0x08 */
    int pad0C;
    int score;          /* 0x10 */
    unsigned char colorA;  /* 0x14 */
    unsigned char colorB;  /* 0x15 */
    unsigned char colorC;  /* 0x16 */
    unsigned char pad17;
} KartSlot;

typedef struct RankRow {
    int id;
    int group;
    float time;
    float best;
} RankRow;

typedef struct RaceEntry {
    unsigned char used;    /* 0x00 */
    unsigned char pad01;
    short count;           /* 0x02 */
    unsigned char pad04[0xC];
    int kart;              /* 0x10 */
    int driver;            /* 0x14 */
    unsigned char flagA;   /* 0x18 */
    unsigned char flagB;   /* 0x19 */
    unsigned char pad1A[2];
    int lap;               /* 0x1C */
    float time;            /* 0x20 */
    float lapTime;         /* 0x24 */
    unsigned char alive;   /* 0x28 */
    unsigned char pad29[3];
} RaceEntry;

/* The score view extends into the race-entry storage. */

extern const float lbl_806D4790; /* 0.0 */
extern const float lbl_806D4798; /* 1000.0 */

extern unsigned char lbl_806D12AD;
extern unsigned char lbl_806D12AE;
extern unsigned char lbl_806D12AF;
extern unsigned char lbl_806D12B0;
extern int lbl_806D12C0;
extern int SetCourseParams_bss_806D12D8;
extern unsigned char lbl_806D12E4[3];
extern volatile unsigned char SetCourseParams_bss_806D1258;
extern volatile int SetCourseParams_bss_806D1280;
extern int SetCourseParams_data_806CF10C;
extern unsigned char g_namCamFlag;
extern unsigned char g_isCommHost;
extern unsigned char g_isPcbHost;
extern unsigned char g_raceStarted;
extern unsigned char g_nonFirstFinishFlag;
extern unsigned char g_finalLapCoinJumpEnabled;
extern int g_currentSceneState;
extern int g_localPcbRole;
extern int g_consecutiveWinsTier;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;
extern int g_reverseRoundFlag;
extern int g_ccClass;

extern void *memset(void *, int, unsigned long);
extern void fn_801D7610(void *playerData, int enabled);
extern void fn_8018CC64(void);

static inline void RaceEntry_Init(RaceEntry *e, float zero, int enabled)
{
    e->used = 0;
    e->count = 0;
    e->kart = -1;
    e->driver = -1;
    e->flagA = 0;
    e->flagB = 0;
    e->lap = 0;
    e->time = zero;
    e->lapTime = zero;
    e->alive = enabled;
}

static inline void RaceEntries_Reset(RaceEntry *e, float zero, int enabled)
{
    int i;

    for (i = 0; i < 8; i++) {
        RaceEntry_Init(&e[i], zero, enabled);
    }
    SetCourseParams_bss_806D12D8 = 0;
}

#pragma push
/* fakematch (permuter): preserve the registers and ordered loads used by the lap reset.
 * natural: initialize each lap to zero and 1000.0f and reset the rank entries. */
#pragma opt_dead_assignments off
void RaceFlow_ResetState_FullColdInit(void)
{
    int i;

    memset(g_playerData, 0, 0x1DC);
    fn_801D7610(g_playerData, 1);
    RaceEntries_Reset(SetCourseParams_bss_805D2948, lbl_806D4790, 1);
    fn_8018CC64();

    lbl_806D12AD = 0;
    lbl_806D12AE = 0;
    lbl_806D12AF = 0;
    g_namCamFlag = 0;
    lbl_806D12C0 = 0;
    g_isCommHost = 0;
    g_currentSceneState = 2;
    g_isPcbHost = 0;
    g_localPcbRole = 0;
    g_consecutiveWinsTier = 0;
    lbl_806D12B0 = 0;
    g_cupId = 1;
    g_longRoundFlag = 0;
    g_courseVariantIdx = 0;
    g_reverseRoundFlag = 0;

    for (i = 0; i < 8; i++) {
        SetCourseParams_bss_805AC600[i].character = -1;
        SetCourseParams_bss_805AC600[i].variant = -1;
        SetCourseParams_bss_805AC600[i].active = 1;
        SetCourseParams_bss_805AC600[i].colorA = 0x24;
        SetCourseParams_bss_805AC600[i].colorB = 0x25;
        SetCourseParams_bss_805AC600[i].colorC = 0x26;
        SetCourseParams_bss_805AC600[i].score = 0;
        RaceSlot_ResetAll_bss_805D2938[i] = 0;
    }

    if (g_cupId >= 0 && g_longRoundFlag >= 0) {
        g_raceStarted = 0;
    }

    SetCourseParams_data_806CF10C = 0;
    if (!SetCourseParams_bss_806D1258) {
        RaceEntry *rank = SetCourseParams_bss_805D2948;
        volatile RankRow *row = SetCourseParams_bss_805B24CC;
        float limit, zero;
        int enabled = 1;

        row[0].id = 0;
        zero = *(volatile const float *)&lbl_806D4790;
        row[0].group = 0;
        limit = *(volatile const float *)&lbl_806D4798;
        row[0].time = zero;
        row[0].best = limit;
        for (i = 1; i < 5; ++i) {
            row[i].id = 0;
            row[i].group = 0;
            row[i].time = zero;
            row[i].best = limit;
        }
        for (i = 5; i < 10; i++) {
            row[i].id = 0;
            row[i].group = enabled;
            row[i].time = zero;
            row[i].best = limit;
        }
        RaceResult_StoreLatest_bss_805B256C.id = 0;
        RaceResult_StoreLatest_bss_805B256C.group = 0;
        RaceResult_StoreLatest_bss_805B256C.time = zero;
        RaceResult_StoreLatest_bss_805B256C.best = limit;
        SetCourseParams_bss_806D1280 = 4;
        SetCourseParams_bss_806D1258 = enabled;
        RaceEntries_Reset(rank, zero, enabled);
    }

    g_ccClass = 0;
    g_nonFirstFinishFlag = 0;
    g_finalLapCoinJumpEnabled = 0;
    lbl_806D12E4[0] = 0;
    lbl_806D12E4[1] = 0;
    lbl_806D12E4[2] = 0;
}
#pragma pop

#undef KartSlot
#undef RaceEntries_Reset
#undef RaceEntry
#undef RaceEntry_Init
#undef RankRow
#undef fn_8018CC64
#undef fn_801D7610
#undef g_ccClass
#undef g_consecutiveWinsTier
#undef g_courseVariantIdx
#undef g_cupId
#undef g_currentSceneState
#undef g_finalLapCoinJumpEnabled
#undef g_isCommHost
#undef g_isPcbHost
#undef g_localPcbRole
#undef g_longRoundFlag
#undef g_namCamFlag
#undef g_nonFirstFinishFlag
#undef g_raceStarted
#undef g_reverseRoundFlag
#undef SetCourseParams_data_806CF10C
#undef SetCourseParams_bss_806D1258
#undef SetCourseParams_bss_806D1280
#undef lbl_806D12AD
#undef lbl_806D12AE
#undef lbl_806D12AF
#undef lbl_806D12B0
#undef lbl_806D12C0
#undef SetCourseParams_bss_806D12D8
#undef lbl_806D12E4
#undef lbl_806D4790
#undef lbl_806D4798
#undef memset
#undef g_playerData
#undef SetCourseParams_bss_805AC600
#undef SetCourseParams_bss_805B24CC
#undef RaceResult_StoreLatest_bss_805B256C
#undef RaceSlot_ResetAll_bss_805D2938
#undef SetCourseParams_bss_805D2948
#pragma cplusplus off

/* ==== ProcessSystemTick.c ==== */
#define Frame_Begin Frame_Begin_p10
#define Frame_PostDrawOverlay Frame_PostDrawOverlay_p10
#define Frame_PostDraw_BackupBuffer Frame_PostDraw_BackupBuffer_p10
#define Frame_UpdatePerFrameState Frame_UpdatePerFrameState_p10
#define PCBComm_Process PCBComm_Process_p10
#define SpriteHandlePool_GC SpriteHandlePool_GC_p10
#define Timer_Decrement Timer_Decrement_p10
#pragma exceptions on
#pragma use_lmw_stmw off
/*
 * ProcessSystemTick @ 0x8009D5F8 (size 0x40).
 *
 * Per-frame system tick: fan-out wrapper that drives the frame-begin/end
 * helpers, the sprite-handle GC pass, the global decrementing timer, and the
 * PCB communication subsystem in a fixed order.
 *
 * The TU sits in `game` lib (CW 1.3.2). #pragma exceptions on/reset wraps
 * the function so CW auto-emits the extab/extabindex entries (matching the
 * AI_GetYaw / Vtable_CallSlot2.cpp pattern).
 */

extern void Frame_Begin(void);
extern void SpriteHandlePool_GC(void);
extern void Frame_PostDraw_BackupBuffer(void);
extern void Timer_Decrement(void);
extern void PCBComm_Process(int a, int b);
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);

#pragma exceptions on
void ProcessSystemTick(void) {
    Frame_Begin();
    SpriteHandlePool_GC();
    Frame_PostDraw_BackupBuffer();
    Timer_Decrement();
    PCBComm_Process(1, 1);
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
}
#pragma exceptions on
#undef Frame_Begin
#undef Frame_PostDrawOverlay
#undef Frame_PostDraw_BackupBuffer
#undef Frame_UpdatePerFrameState
#undef PCBComm_Process
#undef SpriteHandlePool_GC
#undef Timer_Decrement
#pragma cplusplus off

/* ==== RaceContext_Dtor.c ==== */
#define MemoryManager_TimedFree MemoryManager_TimedFree_p11
#define PolymorphicOwner PolymorphicOwner_p11
#define RaceContextView RaceContextView_p11
#define SetCourseParams_data_8040E4D0 lbl_8040E4D0_p11
#define SetCourseParams_data_8040E4DC lbl_8040E4DC_p11
#define lbl_806D10A0 lbl_806D10A0_p11
#pragma exceptions off
#pragma use_lmw_stmw off
/* === extracted from auto_RaceContext_Dtor_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
extern void MemoryManager_TimedFree(void *);

/* --- extern decls: sda21-referenced data --- */
C_REGION_END
#pragma cplusplus on
struct PolymorphicOwner {
    virtual ~PolymorphicOwner();
};
struct RaceContextView {
    void *vtable;
};
extern PolymorphicOwner *lbl_806D10A0;
#pragma cplusplus off
C_REGION_BEGIN

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern unsigned int SetCourseParams_data_8040E4D0[];
extern unsigned int SetCourseParams_data_8040E4DC[];

/* --- function index (1 fns, .text 0x8009D638..0x8009D6CC) ---
 * [  0] 0x8009D638 size:0x94    global RaceContext_Dtor
 */

/* --- forward decls --- */
C_REGION_END
#pragma cplusplus on
extern "C" void *RaceContext_Dtor(RaceContextView *, short);
#pragma cplusplus off
C_REGION_BEGIN

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */
#pragma section R ".extab_user"
__declspec(section ".extab_user") static const unsigned char extab_RaceContext_Dtor[8] = {
    0x10, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */
#pragma section R ".extabindex_user"
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_RaceContext_Dtor = {
    (void *)&RaceContext_Dtor, 0x00000094, (void *)extab_RaceContext_Dtor
};

/* --- asm function bodies (.text order = fn address order) --- */
C_REGION_END
#pragma cplusplus on
#pragma exceptions off
extern "C" void *RaceContext_Dtor(RaceContextView *self, short freeFlag) { /* 0x8009D638 size:0x94 */
    if (self != 0) {
        self->vtable = (void *)SetCourseParams_data_8040E4D0;
        delete lbl_806D10A0;
        lbl_806D10A0 = 0;
        if (self != 0) {
            self->vtable = (void *)SetCourseParams_data_8040E4DC;
        }
        if (freeFlag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#pragma exceptions off
#pragma cplusplus off
C_REGION_BEGIN
#undef MemoryManager_TimedFree
#undef PolymorphicOwner
#undef RaceContextView
#undef SetCourseParams_data_8040E4D0
#undef SetCourseParams_data_8040E4DC
#undef lbl_806D10A0
#pragma cplusplus off

/* ==== RaceContext_InitDefaults.c ==== */
#define CreditMgr_GetCreditCount CreditMgr_GetCreditCount_p12
#define ItemTable_PopulateAliasedSlots ItemTable_PopulateAliasedSlots_p12
#define RaceContext RaceContext_p12
#define RaceContextBase RaceContextBase_p12
#define TitleTracker_GetOrCreateSingleton TitleTracker_GetOrCreateSingleton_p12
#define fn_8018CC64 fn_8018CC64_p12
#define fn_801D7610 fn_801D7610_p12
#define g_ccClass g_ccClass_p12
#define g_consecutiveWinsTier g_consecutiveWinsTier_p12
#define g_currentSceneState g_currentSceneState_p12
#define g_gameMode g_gameMode_p12
#define g_humanPlayerCount g_humanPlayerCount_p12
#define g_isCommHost g_isCommHost_p12
#define g_isPcbHost g_isPcbHost_p12
#define g_kartVariant g_kartVariant_p12
#define g_lakituStartAnimDone g_lakituStartAnimDone_p12
#define g_localPcbRole g_localPcbRole_p12
#define g_timerModeEnabled g_timerModeEnabled_p12
#define lbl_80598A60 lbl_80598A60_p12
#define lbl_806CF110 lbl_806CF110_p12
#define lbl_806CF12C lbl_806CF12C_p12
#define lbl_806D117C lbl_806D117C_p12
#define RaceContext_InitDefaults_bss_806D1259 lbl_806D1259_p12
#define lbl_806D1264 lbl_806D1264_p12
#define lbl_806D1290 lbl_806D1290_p12
#define lbl_806D12B0 lbl_806D12B0_p12
#define lbl_806D12DC lbl_806D12DC_p12
#define lbl_806D12E1 lbl_806D12E1_p12
#define lbl_806D12E2 lbl_806D12E2_p12
#define lbl_806D12E4 lbl_806D12E4_p12
#define memset memset_p12
C_REGION_END
#pragma cplusplus on
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on

extern "C" {
void ItemTable_PopulateAliasedSlots(void);
int CreditMgr_GetCreditCount(int);
void *TitleTracker_GetOrCreateSingleton(void);
void fn_8018CC64(void);
void fn_801D7610(void *, unsigned char);
void *memset(void *, int, unsigned long);
extern int g_ccClass, g_consecutiveWinsTier;
extern int g_currentSceneState, g_gameMode, g_humanPlayerCount, g_kartVariant;
extern int g_localPcbRole, g_timerModeEnabled, lbl_806CF110, lbl_806CF12C;
extern unsigned char g_isCommHost, g_isPcbHost, g_lakituStartAnimDone;
extern unsigned char lbl_806D117C, RaceContext_InitDefaults_bss_806D1259, lbl_806D1290;
extern unsigned char lbl_806D12B0, lbl_806D12E1, lbl_806D12E2;
extern unsigned char lbl_806D1264[3], lbl_806D12E4[3];
extern unsigned char lbl_80598A60[];
}

struct RaceContextBase;
extern "C" RaceContextBase *lbl_806D12DC;
struct RaceContextBase {
    RaceContextBase() { lbl_806D12DC = this; }
    virtual ~RaceContextBase();
};
struct RaceContext : RaceContextBase {
    RaceContext();
    virtual ~RaceContext();
};

#pragma inline_depth(12)
#pragma inline_max_size(1000)
/* fakematch (permuter): retain the slot and rank temporaries when the default
 * course reset is inlined. natural: call the course reset with cup 1. */
#pragma opt_dead_assignments off
#define RACE_SLOTS ((RaceKartSlot *)SetCourseParams_bss_805AC600)
RaceContext::RaceContext() {
    int slot;
    bool noCredit;

    ItemTable_PopulateAliasedSlots();
    if (RaceContext_InitDefaults_bss_806D1259 != 1) {
        for (int bank = 0; bank <= 3; ++bank) {
            signed char fill = (signed char)((signed char)lbl_80598A60[0x21] - 1);
            memset(SetCourseParams_bss_805B2580 + bank * 0x8000, fill, 0x8000);
        }
        RaceContext_InitDefaults_bss_806D1259 = 1;
    }

    g_timerModeEnabled = 1;
    SetDefaultCourseParameters();

    g_ccClass = 0;
    slot = 0;

    /* fakematch (permuter): CW stores the first driver through the pool anchor.
     * natural: initialize the seven CPU slots together. */
    SetCourseParams_bss_805AC600[0].driverId = 6;
    RACE_SLOTS[slot].charId = 1;
    RACE_SLOTS[slot].field8 = 1;
    RACE_SLOTS[slot].fieldC = 0;
    RACE_SLOTS[slot].kartVariant = 0;
    for (slot = 1; slot < 7; ++slot) {
        RACE_SLOTS[slot].driverId = 6;
        RACE_SLOTS[slot].charId = slot + 1;
        RACE_SLOTS[slot].field8 = 1;
        RACE_SLOTS[slot].fieldC = 0;
        RACE_SLOTS[slot].kartVariant = 0;
    }
    RACE_SLOTS[7].driverId = 0;
    RACE_SLOTS[7].charId = 0;
    RACE_SLOTS[7].field8 = 1;
    RACE_SLOTS[7].fieldC = 0;
    RACE_SLOTS[7].kartVariant = 0;
    RACE_SLOTS[7].items[0] = 0x2B;
    RACE_SLOTS[7].items[1] = 0x2D;
    RACE_SLOTS[7].items[2] = 0x32;
    lbl_806D1264[0] = 0x2B;
    lbl_806D1264[1] = 0x2D;
    lbl_806D1264[2] = 0x32;
    g_lakituStartAnimDone = 0;
    lbl_806D1290 = 0;
    lbl_806CF110 = 1;
    g_gameMode = 0;
    g_isCommHost = 0;
    g_currentSceneState = 2;
    g_isPcbHost = 0;
    g_localPcbRole = 0;
    lbl_806D12B0 = 0;
    g_kartVariant = -1;
    g_humanPlayerCount = -1;
    g_consecutiveWinsTier = 0;
    lbl_806CF12C = -1;
    memset(g_playerData, 0, 0x1DC);
    fn_801D7610(g_playerData, 1);
    fn_8018CC64();
    TitleTracker_GetOrCreateSingleton();
    noCredit = CreditMgr_GetCreditCount(0) <= 0;
    lbl_806D12E1 = 0;
    lbl_806D117C = noCredit;
    lbl_806D12E2 = 0;
    lbl_806D12E4[0] = 0;
    lbl_806D12E4[1] = 0;
    lbl_806D12E4[2] = 0;
}

#undef RACE_SLOTS
#pragma pop
#pragma exceptions off
#pragma cplusplus off
C_REGION_BEGIN
#undef CreditMgr_GetCreditCount
#undef ItemTable_PopulateAliasedSlots
#undef RaceContext
#undef RaceContextBase
#undef TitleTracker_GetOrCreateSingleton
#undef fn_8018CC64
#undef fn_801D7610
#undef g_ccClass
#undef g_consecutiveWinsTier
#undef g_currentSceneState
#undef g_gameMode
#undef g_humanPlayerCount
#undef g_isCommHost
#undef g_isPcbHost
#undef g_kartVariant
#undef g_lakituStartAnimDone
#undef g_localPcbRole
#undef g_timerModeEnabled
#undef lbl_80598A60
#undef lbl_806CF110
#undef lbl_806CF12C
#undef lbl_806D117C
#undef RaceContext_InitDefaults_bss_806D1259
#undef lbl_806D1264
#undef lbl_806D1290
#undef lbl_806D12B0
#undef lbl_806D12DC
#undef lbl_806D12E1
#undef lbl_806D12E2
#undef lbl_806D12E4
#undef memset
#pragma cplusplus off

/* ==== RaceContext_EnsureSingleton.c ==== */
#define RaceContext RaceContext_p12
#define SetCourseParams_data_8040E4DC lbl_8040E4DC_p13
#define lbl_806D12DC lbl_806D12DC_p13
#pragma exceptions on
#pragma use_lmw_stmw off
#include "game/singleton.h"
/* Lazily created race context singleton and its deleting destructor. */
C_REGION_END
#pragma cplusplus on

struct RaceContextBaseView {
    void *vtable;
};

extern "C" {
void MemoryManager_TimedFree(void *p);
extern RaceContext *lbl_806D12DC;
extern void *SetCourseParams_data_8040E4DC[];
}

extern "C" RaceContext *RaceContext_EnsureSingleton(void)
{
    RaceContext *instance = SINGLETON_INSTANCE(lbl_806D12DC);
    if (instance == 0) {
        new RaceContext;
    }
    return SINGLETON_INSTANCE(lbl_806D12DC);
}

extern "C" RaceContextBaseView *dtor_8009DCE0(RaceContextBaseView *self, short flag)
{
    if (self) {
        self->vtable = SetCourseParams_data_8040E4DC;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
#undef RaceContext
#undef SetCourseParams_data_8040E4DC
#undef lbl_806D12DC
#pragma cplusplus off
C_REGION_BEGIN

/* ==== KartDriverArray_StaticCtor.c ==== */
#define RaceContextArray_Dtor RaceContextArray_Dtor_p14
#define RaceContextArray_Init RaceContextArray_Init_p14
#define __register_global_object __register_global_object_p14
#define KartDriverArray_StaticCtor_bss_805AC6C0 ((unsigned char *)KartDriverArray_StaticCtor_bss_805AC6C0)
#define SetCourseParams_bss_805AC6CC ((unsigned char *)SetCourseParams_bss_805AC6CC)
#pragma exceptions on
#pragma use_lmw_stmw off
extern void *RaceContextArray_Init(void *);
extern void *RaceContextArray_Dtor(void *, short);
extern void __register_global_object(void *object, void *dtor, void *regmem);

void KartDriverArray_StaticCtor(void)
{
    __register_global_object(RaceContextArray_Init(SetCourseParams_bss_805AC6CC), (void *)RaceContextArray_Dtor, KartDriverArray_StaticCtor_bss_805AC6C0);
}

__declspec(section ".ctors") static void (*const s_KartDriverArray_StaticCtor_ctor)(void) = KartDriverArray_StaticCtor;
#undef RaceContextArray_Dtor
#undef RaceContextArray_Init
#undef __register_global_object
#undef KartDriverArray_StaticCtor_bss_805AC6C0
#undef SetCourseParams_bss_805AC6CC
#pragma cplusplus off
C_REGION_END
