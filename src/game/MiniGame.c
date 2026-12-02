/*
 * Mini-game setup (.text 0x80122E80..0x8012347C): the per-course tables and
 * their lookups, the mini-game base class clCGame, the factory
 * MiniGame_CreateByCourseid and the timer lookup. One translation unit: its
 * static initializer (__sinit_MiniGame_c, the last function) fills the last entry of
 * the 24 step tables, which sit between the first and the second pointer
 * table of this file's .data.
 * Compiled with -inline deferred (base list and __vt__9clCGameKP come before the
 * factory's jump table in .data), so the functions are written from the last
 * address to the first.
 *
 * The constant tables in .rodata 0x80355078..0x80355840 are still defined in
 * game/autodata/rodata_80355078.c.
 */
#include "game/types/clJobRunner.h"

void *operator new(unsigned long size);
void operator delete(void *p);

extern "C" {
extern int g_courseVariantIdx;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_roundIndex;
extern int g_ccClass;
extern const int MiniGame_GetTimerValue_rodata_80355078[][3][2];
extern const int MiniGame_GetTimerValue_rodata_803554E0[][3][2];
extern unsigned char IsCardValid(void);
void HSD_FObjForceLinearInterp(int);
void clEnemyParam_Release();
void SetCourseScene3D(void *);
struct CoinTable;

extern char lbl_80355138[];
extern char lbl_80355150[];
extern char lbl_80355168[];
extern char lbl_80355180[];
extern char lbl_80355198[];
extern char lbl_803551B0[];
extern char lbl_803551C8[];
extern char lbl_803551D0[];
extern char lbl_803551D8[];
extern char lbl_803551E0[];
extern char lbl_803551E8[];
extern char lbl_803551F0[];
extern char lbl_803551F8[];
extern char lbl_8035520C[];
extern char lbl_80355220[];
extern char lbl_80355234[];
extern char lbl_80355248[];
extern char lbl_8035525C[];
extern char lbl_80355270[];
extern char lbl_803552A4[];
extern char lbl_803552D8[];
extern char lbl_8035530C[];
extern char lbl_80355340[];
extern char lbl_80355374[];
extern char lbl_803553A8[];
extern char lbl_803553AC[];
extern char lbl_803553B0[];
extern char lbl_803553B4[];
extern char lbl_803553B8[];
extern char lbl_803553BC[];
extern char lbl_803553C0[];
extern char lbl_803553C4[];
extern char lbl_803553C8[];
extern char lbl_803553CC[];
extern char lbl_803553D0[];
extern char lbl_803553D4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553D8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553DC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553E0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553E4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553E8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553EC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803553F0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355400[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355410[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355420[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355430[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355440[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355450[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355454[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355458[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035545C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355460[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355464[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355468[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035546C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355470[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355474[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355478[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035547C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355480[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355484[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355488[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035548C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355490[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355494[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355498[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035549C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554A0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554A4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554A8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554AC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554B0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554B4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554B8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554BC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554C0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554C4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554C8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554CC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554D0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554D4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554D8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803554DC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803555A0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803555B8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803555D0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803555E8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355600[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355618[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355630[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355638[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355640[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355648[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355650[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355658[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355660[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355674[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355688[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035569C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803556B0[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803556C4[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803556D8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035570C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355740[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355774[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803557A8[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_803557DC[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355810[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355814[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355818[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035581C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355820[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355824[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355828[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035582C[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355830[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355834[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_80355838[];
extern char NokoNokoChallenge_GetCoinDivisor_rodata_8035583C[];

/* A step table: (threshold, value) pairs closed by an end marker. */
struct MiniGameStep {
    int a;
    int b;
};

/* The four end markers (.sdata2 0x806D6E18..0x806D6E38). Copying one into the
 * last element of a table is not a constant initializer in this compiler, so
 * the 24 tables below live in .data and get their last element from the
 * static initializer. */
extern const MiniGameStep lbl_806D6E18 = { -1, -1 };
extern const MiniGameStep lbl_806D6E20 = { -1, -1 };
extern const MiniGameStep lbl_806D6E28 = { -1, -1 };
extern const MiniGameStep lbl_806D6E30 = { -1, -1 };
#define kStepEnd0 lbl_806D6E18
#define kStepEnd1 lbl_806D6E20
#define kStepEnd2 lbl_806D6E28
#define kStepEnd3 lbl_806D6E30

/* .data 0x8048DAA8..0x8048E138 */
#pragma force_active on
const float *lbl_8048DAA8[8][3][2] = {
    (const float *)&lbl_80355138,
    (const float *)&lbl_80355150,
    (const float *)&lbl_80355168,
    (const float *)&lbl_80355180,
    (const float *)&lbl_80355198,
    (const float *)&lbl_803551B0,
    (const float *)&lbl_803551C8,
    (const float *)&lbl_803551D0,
    (const float *)&lbl_803551D8,
    (const float *)&lbl_803551E0,
    (const float *)&lbl_803551E8,
    (const float *)&lbl_803551F0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (const float *)&lbl_803551F8,
    (const float *)&lbl_8035520C,
    (const float *)&lbl_80355220,
    (const float *)&lbl_80355234,
    (const float *)&lbl_80355248,
    (const float *)&lbl_8035525C,
    (const float *)&lbl_80355270,
    (const float *)&lbl_803552A4,
    (const float *)&lbl_803552D8,
    (const float *)&lbl_8035530C,
    (const float *)&lbl_80355340,
    (const float *)&lbl_80355374,
    (const float *)&lbl_803553A8,
    (const float *)&lbl_803553AC,
    (const float *)&lbl_803553B0,
    (const float *)&lbl_803553B4,
    (const float *)&lbl_803553B8,
    (const float *)&lbl_803553BC,
    (const float *)&lbl_803553C0,
    (const float *)&lbl_803553C4,
    (const float *)&lbl_803553C8,
    (const float *)&lbl_803553CC,
    (const float *)&lbl_803553D0,
    (const float *)&lbl_803553D4
};
extern const MiniGameStep rodata_80355078_data_8048DB68[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, kStepEnd0 };
extern const MiniGameStep rodata_80355078_data_8048DB98[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, kStepEnd0 };
extern const MiniGameStep rodata_80355078_data_8048DBC8[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, kStepEnd0 };
extern const MiniGameStep rodata_80355078_data_8048DBF8[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, kStepEnd0 };
extern const MiniGameStep rodata_80355078_data_8048DC28[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, kStepEnd0 };
extern const MiniGameStep rodata_80355078_data_8048DC58[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, kStepEnd0 };
extern const MiniGameStep rodata_80355078_data_8048DC88[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, kStepEnd2 };
extern const MiniGameStep rodata_80355078_data_8048DCB0[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, kStepEnd2 };
extern const MiniGameStep rodata_80355078_data_8048DCD8[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, kStepEnd2 };
extern const MiniGameStep rodata_80355078_data_8048DD00[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, kStepEnd2 };
extern const MiniGameStep rodata_80355078_data_8048DD28[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, kStepEnd2 };
extern const MiniGameStep rodata_80355078_data_8048DD50[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, kStepEnd2 };
extern const MiniGameStep rodata_80355078_data_8048DD78[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, kStepEnd1 };
extern const MiniGameStep rodata_80355078_data_8048DDA0[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, kStepEnd1 };
extern const MiniGameStep rodata_80355078_data_8048DDC8[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, kStepEnd1 };
extern const MiniGameStep rodata_80355078_data_8048DDF0[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, kStepEnd1 };
extern const MiniGameStep rodata_80355078_data_8048DE18[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, kStepEnd1 };
extern const MiniGameStep rodata_80355078_data_8048DE40[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, kStepEnd1 };
extern const MiniGameStep rodata_80355078_data_8048DE68[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, kStepEnd3 };
extern const MiniGameStep rodata_80355078_data_8048DEA0[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, kStepEnd3 };
extern const MiniGameStep rodata_80355078_data_8048DED8[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, kStepEnd3 };
extern const MiniGameStep rodata_80355078_data_8048DF10[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, kStepEnd3 };
extern const MiniGameStep rodata_80355078_data_8048DF48[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, kStepEnd3 };
extern const MiniGameStep rodata_80355078_data_8048DF80[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, kStepEnd3 };
struct CoinTable * NokoNokoChallenge_GetCoinDivisor_data_8048DFB8[8][3][2] = { (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355480, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355484, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355488, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035548C, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355490, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355494, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553D8, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553DC, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553E0, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553E4, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553E8, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553EC, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355498, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035549C, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554A0, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554A4, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554A8, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554AC, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554B0, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554B4, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554B8, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554BC, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554C0, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554C4, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803553F0, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355400, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355410, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355420, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355430, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355440, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355450, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355454, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355458, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035545C, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355460, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355464, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355468, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035546C, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355470, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355474, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355478, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035547C, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554C8, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554CC, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554D0, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554D4, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554D8, (struct CoinTable *)&NokoNokoChallenge_GetCoinDivisor_rodata_803554DC };
const float * MiniGame_GetCourseData_data_8048E078[8][3][2] = { (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803555A0, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803555B8, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803555D0, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803555E8, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355600, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355618, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355630, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355638, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355640, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355648, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355650, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355658, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355660, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355674, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355688, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035569C, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803556B0, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803556C4, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803556D8, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035570C, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355740, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355774, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803557A8, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_803557DC, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355810, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355814, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355818, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035581C, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355820, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355824, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355828, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035582C, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355830, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355834, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_80355838, (const float *)&NokoNokoChallenge_GetCoinDivisor_rodata_8035583C };
#pragma force_active reset
/* Cup-to-course helpers for the NokoNoko challenge coin tables. MiniGame
 * emits the card-valid table before the card-invalid table.
 */
extern int g_cupId;
extern int g_roundIndex;
extern int g_ccClass;
extern unsigned char IsCardValid(void);

static inline int course_index(void) {
    int course = g_cupId;
    if (course >= 9) {
        course -= 9;
    } else {
        course -= 1;
    }
    return course;
}

static inline int round_half(void) {
    return g_roundIndex > 3 ? 1 : 0;
}

}

/* clCGame: the mini-game base class (coin challenges, rival run, ...). Its
 * destructor is the key function; Update and Draw are empty. */
struct clCGame : clJobRunner {
    float x4;
    virtual ~clCGame();
    virtual int Update();
    virtual void Draw();
};

class SuikaBall {
    char data[0x6c];
public:
    SuikaBall();
};

class NokoNokoChallenge {
    char data[0x48];
public:
    NokoNokoChallenge();
};

class ReverseChallenge {
    char data[0x4c];
public:
    ReverseChallenge();
};

class BiribiriLand {
    char data[0x44];
public:
    BiribiriLand();
};

class CGameCoin {
    char data[0xc4];
public:
    CGameCoin();
};

class RivalRun {
    char data[0x3c];
public:
    RivalRun();
};

class MiniGame_CoinChallenge {
    char data[0x48];
public:
    MiniGame_CoinChallenge();
};

class JumpDistanceMode {
    char data[0x8c];
public:
    JumpDistanceMode();
};

static inline int CupIndex(void) {
    int cup = g_cupId;
    if (cup >= 9) {
        cup -= 9;
    } else {
        cup -= 1;
    }
    return cup;
}

extern "C" int IsUraCourseFromSubMode(void);

/* The unit is compiled with -inline deferred: functions are generated in
 * reverse source order, so the definitions below run from the last address
 * to the first. */
void clCGame::Draw() {
}

int clCGame::Update() {
}

extern "C" int MiniGame_GetTimerValue(void) {
    int cup = CupIndex();
    int ura = IsUraCourseFromSubMode();
    int cc = g_ccClass;
    if (cup < 0 || ura < 0 || cc < 0) {
        return 0;
    }
    if (IsCardValid() == 0) {
        return MiniGame_GetTimerValue_rodata_803554E0[cup][cc][ura];
    }
    return MiniGame_GetTimerValue_rodata_80355078[cup][cc][ura];
}

extern "C" int fn_801231AC(void) {
    int cup = CupIndex();
    if (cup < 0 || IsUraCourseFromSubMode() < 0) {
        return 0;
    }
    return 0;
}

extern "C" int IsUraCourseFromSubMode(void) {
    return g_roundIndex > 3 ? 1 : 0;
}

void *MiniGame_CreateByCourseid(void) {
    g_longRoundFlag = 0;
    g_courseVariantIdx = 0;

    switch (g_cupId) {
    case 9:
        return new SuikaBall;
    case 10:
        return new NokoNokoChallenge;
    case 11:
        return new ReverseChallenge;
    case 12:
        return new BiribiriLand;
    case 13:
        return new CGameCoin;
    case 14:
        return new RivalRun;
    case 15:
        return new MiniGame_CoinChallenge;
    case 16:
        return new JumpDistanceMode;
    default:
        return 0;
    }
}

clCGame::~clCGame() {
    HSD_FObjForceLinearInterp(0);
    clEnemyParam_Release();
    SetCourseScene3D(0);
}

extern "C" {
#pragma exceptions on
const float *MiniGame_GetCourseData(void) {
    int course = course_index();
    int half = round_half();
    int cc = g_ccClass;

    if (course < 0 || half < 0 || cc < 0) {
        return 0;
    }
    if (IsCardValid() == 0) {
        return MiniGame_GetCourseData_data_8048E078[course][cc][half];
    } else {
        return lbl_8048DAA8[course][cc][half];
    }
}
#pragma exceptions reset

struct CoinTable *NokoNokoChallenge_GetCoinDivisor(void) {
    int course = course_index();
    int half = round_half();
    int cc = g_ccClass;

    if (course < 0 || half < 0 || cc < 0) {
        return 0;
    }
    return NokoNokoChallenge_GetCoinDivisor_data_8048DFB8[course][cc][half];
}

}

/* The static initializer saves r14..r31 with stmw. The step tables are const
 * objects on purpose: stores into a non-const table get a scheduling edge
 * from the stmw and the prologue comes out in another order
 * (docs/regalloc_patterns.md section 121). */
#pragma use_lmw_stmw on
