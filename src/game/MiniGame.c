/*
 * Mini-game setup (.text 0x80122BB0..0x8012347C): the per-course tables and
 * their lookups, the mini-game base class clCGame, the factory
 * MiniGame_CreateByCourseid and the timer lookup. One translation unit: its
 * static initializer (__sinit_MiniGame_c, the last function) fills the last entry of
 * the 24 step tables, which sit between the first and the second pointer
 * table of this file's .data.
 * Compiled with -inline deferred (base list and vtable come before the
 * factory's jump table in .data), so the functions are written from the last
 * address to the first.
 */
#include "game/mapeffect/WeatherSystem.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"
#include "game/types/clJobRunner.h"
#include "game/types/size_t.h"


extern "C" {
#include "game/clGame.h"
extern const int g_mgTimeLimitCard[][3][2];
extern const int g_mgTimeLimit[][3][2];
#include "game/SpriteGroupCreate.h"
void HSD_FObjForceLinearInterp(int);
void clEnemyParam_Release();
struct CoinTable;


/* A step table: (threshold, value) pairs closed by an end marker. */
struct MiniGameStep {
    int a;
    int b;
};

/* The four end markers (.sdata2 0x806D6E18..0x806D6E38). Copying one into the
 * last element of a table is not a constant initializer in this compiler, so
 * the 24 tables below live in .data and get their last element from the
 * static initializer. */
extern const MiniGameStep g_miniGameStepEnd0 = { -1, -1 };
extern const MiniGameStep g_miniGameStepEnd1 = { -1, -1 };
extern const MiniGameStep g_miniGameStepEnd2 = { -1, -1 };
extern const MiniGameStep g_miniGameStepEnd3 = { -1, -1 };

/* Defined in .data below; the coin tables point at them. */
extern const MiniGameStep g_miniGameCoinStepsA0[];
extern const MiniGameStep g_miniGameCoinStepsA1[];
extern const MiniGameStep g_miniGameCoinStepsA2[];
extern const MiniGameStep g_miniGameCoinStepsA3[];
extern const MiniGameStep g_miniGameCoinStepsA4[];
extern const MiniGameStep g_miniGameCoinStepsA5[];
extern const MiniGameStep g_miniGameCoinStepsB0[];
extern const MiniGameStep g_miniGameCoinStepsB1[];
extern const MiniGameStep g_miniGameCoinStepsB2[];
extern const MiniGameStep g_miniGameCoinStepsB3[];
extern const MiniGameStep g_miniGameCoinStepsB4[];
extern const MiniGameStep g_miniGameCoinStepsB5[];
extern const MiniGameStep g_miniGameCoinStepsC0[];
extern const MiniGameStep g_miniGameCoinStepsC1[];
extern const MiniGameStep g_miniGameCoinStepsC2[];
extern const MiniGameStep g_miniGameCoinStepsC3[];
extern const MiniGameStep g_miniGameCoinStepsC4[];
extern const MiniGameStep g_miniGameCoinStepsC5[];
extern const MiniGameStep g_miniGameCoinStepsD0[];
extern const MiniGameStep g_miniGameCoinStepsD1[];
extern const MiniGameStep g_miniGameCoinStepsD2[];
extern const MiniGameStep g_miniGameCoinStepsD3[];
extern const MiniGameStep g_miniGameCoinStepsD4[];
extern const MiniGameStep g_miniGameCoinStepsD5[];

/* .rodata 0x80355078..0x80355840: the timer, card and coin tables the lookups
 * below index. */
/* Per-course parameter records (member types read off the values, not from
 * code): DK a float and a count, KP five words with a flag byte last, RB
 * thirteen words. */
typedef struct MiniGameKPParams {
    int i_00;
    float f_04;
    int i_08[2];
    unsigned char flag;
} MiniGameKPParams;
typedef struct MiniGameDKParams {
    float f_00;
    int i_04;
} MiniGameDKParams;

typedef struct MiniGameRBParams {
    int i_00;
    float f_04[4];
    int i_14[8];
} MiniGameRBParams;


const int g_mgTimeLimitCard[8][3][2] = {
    { { 20, 15 }, { 20, 15 }, { 20, 15 } },
    { { 35, 30 }, { 35, 30 }, { 35, 30 } },
    { { 30, 25 }, { 30, 20 }, { 30, 15 } },
    { { 45, 40 }, { 45, 38 }, { 45, 32 } },
    { { 35, 32 }, { 30, 38 }, { 30, 32 } },
    { { 120, 120 }, { 90, 80 }, { 90, 80 } },
    { { 60, 50 }, { 60, 50 }, { 60, 50 } },
    { { 30, 30 }, { 30, 30 }, { 30, 30 } }
};
const float g_mgCardMR_cc0h0[6] = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const float g_mgCardMR_cc0h1[6] = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const float g_mgCardMR_cc1h0[6] = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const float g_mgCardMR_cc1h1[6] = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const float g_mgCardMR_cc2h0[6] = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const float g_mgCardMR_cc2h1[6] = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const MiniGameDKParams g_mgCardDK[6] = {
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 }
};
const MiniGameKPParams g_mgCardKP_cc0h0 = { 0, 6.0f, { 70, 120 }, 0 };
const MiniGameKPParams g_mgCardKP_cc0h1 = { 0, 5.0f, { 60, 120 }, 0 };
const MiniGameKPParams g_mgCardKP_cc1h0 = { 0, 6.0f, { 50, 120 }, 0 };
const MiniGameKPParams g_mgCardKP_cc1h1 = { 0, 5.0f, { 40, 120 }, 0 };
const MiniGameKPParams g_mgCardKP_cc2h0 = { 0, 6.0f, { 50, 120 }, 1 };
const MiniGameKPParams g_mgCardKP_cc2h1 = { 0, 5.0f, { 40, 120 }, 1 };
const MiniGameRBParams g_mgCardRB_cc0h0 = { 0, { 3.0f, 0.8f, 0.85f, 0.95f }, { 60, 60, 1, 2, 3, 2, 1, 3 } };
const MiniGameRBParams g_mgCardRB_cc0h1 = { 0, { 4.5f, 0.9f, 1.0f, 1.0f }, { 30, 30, 1, 3, 2, 2, 1, 3 } };
const MiniGameRBParams g_mgCardRB_cc1h0 = { 0, { 3.0f, 0.9f, 1.0f, 1.0f }, { 45, 30, 1, 2, 3, 2, 1, 3 } };
const MiniGameRBParams g_mgCardRB_cc1h1 = { 0, { 4.5f, 0.95f, 1.0f, 1.0f }, { 30, 30, 1, 3, 2, 2, 1, 3 } };
const MiniGameRBParams g_mgCardRB_cc2h0 = { 0, { 3.0f, 0.9f, 1.0f, 1.0f }, { 30, 30, 1, 2, 3, 2, 1, 3 } };
const MiniGameRBParams g_mgCardRB_cc2h1 = { 0, { 4.5f, 0.95f, 1.0f, 1.0f }, { 15, 30, 1, 3, 2, 2, 1, 3 } };
const float g_mgCardYI[6] = {
    75.0f,
    75.0f,
    75.0f,
    75.0f,
    75.0f,
    75.0f
};
const float g_mgCardDN[6] = {
    70.0f,
    70.0f,
    70.0f,
    70.0f,
    70.0f,
    70.0f
};
const int g_mgCoinDK[6] = {
    1,
    1,
    1,
    1,
    1,
    1
};
/* element type read off the values (all small integers), not from code */
const int g_mgCoinKP_cc0h0[4] = {
    3, 6, 9, 15
};
/* element type read off the values (all small integers), not from code */
const int g_mgCoinKP_cc0h1[4] = {
    3, 6, 9, 15
};
/* element type read off the values (all small integers), not from code */
const int g_mgCoinKP_cc1h0[4] = {
    3, 6, 9, 15
};
/* element type read off the values (all small integers), not from code */
const int g_mgCoinKP_cc1h1[4] = {
    3, 6, 9, 15
};
/* element type read off the values (all small integers), not from code */
const int g_mgCoinKP_cc2h0[4] = {
    3, 6, 9, 15
};
/* element type read off the values (all small integers), not from code */
const int g_mgCoinKP_cc2h1[4] = {
    3, 6, 9, 15
};
const int g_mgCoinRB[6] = {
    15,
    15,
    15,
    15,
    15,
    15
};
const int g_mgCoinYI[6] = {
    5,
    5,
    5,
    5,
    5,
    5
};
const MiniGameStep *const g_mgCoinMR[6] = {
    g_miniGameCoinStepsA0,
    g_miniGameCoinStepsA1,
    g_miniGameCoinStepsA2,
    g_miniGameCoinStepsA3,
    g_miniGameCoinStepsA4,
    g_miniGameCoinStepsA5
};
const MiniGameStep *const g_mgCoinWC[6] = {
    g_miniGameCoinStepsB0,
    g_miniGameCoinStepsB1,
    g_miniGameCoinStepsB2,
    g_miniGameCoinStepsB3,
    g_miniGameCoinStepsB4,
    g_miniGameCoinStepsB5
};
const MiniGameStep *const g_mgCoinPC[6] = {
    g_miniGameCoinStepsC0,
    g_miniGameCoinStepsC1,
    g_miniGameCoinStepsC2,
    g_miniGameCoinStepsC3,
    g_miniGameCoinStepsC4,
    g_miniGameCoinStepsC5
};
const MiniGameStep *const g_mgCoinDN[6] = {
    g_miniGameCoinStepsD0,
    g_miniGameCoinStepsD1,
    g_miniGameCoinStepsD2,
    g_miniGameCoinStepsD3,
    g_miniGameCoinStepsD4,
    g_miniGameCoinStepsD5
};
const int g_mgTimeLimit[8][3][2] = {
    { { 20, 15 }, { 20, 15 }, { 20, 15 } },
    { { 35, 30 }, { 35, 30 }, { 35, 30 } },
    { { 30, 25 }, { 30, 20 }, { 30, 15 } },
    { { 45, 40 }, { 45, 38 }, { 45, 32 } },
    { { 35, 32 }, { 30, 38 }, { 30, 32 } },
    { { 120, 120 }, { 90, 80 }, { 90, 80 } },
    { { 60, 50 }, { 60, 50 }, { 60, 50 } },
    { { 30, 30 }, { 30, 30 }, { 30, 30 } }
};
/* element type read off the values (all floats), not from code */
const float g_mgCourseMR_cc0h0[6] = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
/* element type read off the values (all floats), not from code */
const float g_mgCourseMR_cc0h1[6] = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
/* element type read off the values (all floats), not from code */
const float g_mgCourseMR_cc1h0[6] = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
/* element type read off the values (all floats), not from code */
const float g_mgCourseMR_cc1h1[6] = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
/* element type read off the values (all floats), not from code */
const float g_mgCourseMR_cc2h0[6] = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
/* element type read off the values (all floats), not from code */
const float g_mgCourseMR_cc2h1[6] = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const MiniGameDKParams g_mgCourseDK[6] = {
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 }
};
const MiniGameKPParams g_mgCourseKP_cc0h0 = { 0, 6.0f, { 70, 120 }, 0 };
const MiniGameKPParams g_mgCourseKP_cc0h1 = { 0, 5.0f, { 60, 120 }, 0 };
const MiniGameKPParams g_mgCourseKP_cc1h0 = { 0, 6.0f, { 50, 120 }, 0 };
const MiniGameKPParams g_mgCourseKP_cc1h1 = { 0, 5.0f, { 40, 120 }, 0 };
const MiniGameKPParams g_mgCourseKP_cc2h0 = { 0, 6.0f, { 50, 120 }, 1 };
const MiniGameKPParams g_mgCourseKP_cc2h1 = { 0, 5.0f, { 40, 120 }, 1 };
const MiniGameRBParams g_mgCourseRB_cc0h0 = { 0, { 3.0f, 0.65f, 0.75f, 0.85f }, { 180, 60, 1, 2, 3, 3, 1, 2 } };
const MiniGameRBParams g_mgCourseRB_cc0h1 = { 0, { 4.5f, 0.7f, 0.75f, 0.92f }, { 90, 60, 1, 3, 2, 1, 3, 2 } };
const MiniGameRBParams g_mgCourseRB_cc1h0 = { 0, { 3.0f, 0.75f, 0.95f, 0.95f }, { 90, 60, 1, 2, 3, 2, 3, 1 } };
const MiniGameRBParams g_mgCourseRB_cc1h1 = { 0, { 4.5f, 0.8f, 1.0f, 1.0f }, { 60, 60, 1, 3, 2, 1, 3, 2 } };
const MiniGameRBParams g_mgCourseRB_cc2h0 = { 0, { 3.0f, 0.85f, 1.0f, 1.0f }, { 90, 60, 1, 2, 3, 2, 3, 1 } };
const MiniGameRBParams g_mgCourseRB_cc2h1 = { 0, { 4.5f, 0.9f, 1.0f, 1.0f }, { 60, 60, 1, 3, 2, 1, 3, 2 } };
const float g_mgCourseYI[6] = {
    75.0f,
    75.0f,
    75.0f,
    75.0f,
    75.0f,
    75.0f
};
const float g_mgCourseDN[6] = {
    70.0f,
    70.0f,
    70.0f,
    70.0f,
    70.0f,
    70.0f
};

/* .data 0x8048DAA8..0x8048E138 */
const float *g_miniGameCardCourseData[8][3][2] = {
    (const float *)&g_mgCardMR_cc0h0,
    (const float *)&g_mgCardMR_cc0h1,
    (const float *)&g_mgCardMR_cc1h0,
    (const float *)&g_mgCardMR_cc1h1,
    (const float *)&g_mgCardMR_cc2h0,
    (const float *)&g_mgCardMR_cc2h1,
    (const float *)&g_mgCardDK[0],
    (const float *)&g_mgCardDK[1],
    (const float *)&g_mgCardDK[2],
    (const float *)&g_mgCardDK[3],
    (const float *)&g_mgCardDK[4],
    (const float *)&g_mgCardDK[5],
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
    (const float *)&g_mgCardKP_cc0h0,
    (const float *)&g_mgCardKP_cc0h1,
    (const float *)&g_mgCardKP_cc1h0,
    (const float *)&g_mgCardKP_cc1h1,
    (const float *)&g_mgCardKP_cc2h0,
    (const float *)&g_mgCardKP_cc2h1,
    (const float *)&g_mgCardRB_cc0h0,
    (const float *)&g_mgCardRB_cc0h1,
    (const float *)&g_mgCardRB_cc1h0,
    (const float *)&g_mgCardRB_cc1h1,
    (const float *)&g_mgCardRB_cc2h0,
    (const float *)&g_mgCardRB_cc2h1,
    (const float *)&g_mgCardYI[0],
    (const float *)&g_mgCardYI[1],
    (const float *)&g_mgCardYI[2],
    (const float *)&g_mgCardYI[3],
    (const float *)&g_mgCardYI[4],
    (const float *)&g_mgCardYI[5],
    (const float *)&g_mgCardDN[0],
    (const float *)&g_mgCardDN[1],
    (const float *)&g_mgCardDN[2],
    (const float *)&g_mgCardDN[3],
    (const float *)&g_mgCardDN[4],
    (const float *)&g_mgCardDN[5]
};
/* Coin step tables, {threshold, coins} pairs ending in a {-1, -1} sentinel,
 * reached through g_nokoNokoCoinTables. The four groups A-D hold six copies
 * each of the same thresholds. */
extern const MiniGameStep g_miniGameCoinStepsA0[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsA1[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsA2[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsA3[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsA4[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsA5[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 }, { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsB0[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsB1[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsB2[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsB3[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsB4[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsB5[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 }, g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsC0[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsC1[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsC2[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsC3[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsC4[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsC5[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 }, g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsD0[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsD1[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsD2[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsD3[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsD4[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsD5[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 }, { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
struct CoinTable *g_nokoNokoCoinTables[8][3][2] = {
    {
        { (struct CoinTable *)&g_mgCoinMR[0], (struct CoinTable *)&g_mgCoinMR[1] },
        { (struct CoinTable *)&g_mgCoinMR[2], (struct CoinTable *)&g_mgCoinMR[3] },
        { (struct CoinTable *)&g_mgCoinMR[4], (struct CoinTable *)&g_mgCoinMR[5] },
    },
    {
        { (struct CoinTable *)&g_mgCoinDK[0], (struct CoinTable *)&g_mgCoinDK[1] },
        { (struct CoinTable *)&g_mgCoinDK[2], (struct CoinTable *)&g_mgCoinDK[3] },
        { (struct CoinTable *)&g_mgCoinDK[4], (struct CoinTable *)&g_mgCoinDK[5] },
    },
    {
        { (struct CoinTable *)&g_mgCoinWC[0], (struct CoinTable *)&g_mgCoinWC[1] },
        { (struct CoinTable *)&g_mgCoinWC[2], (struct CoinTable *)&g_mgCoinWC[3] },
        { (struct CoinTable *)&g_mgCoinWC[4], (struct CoinTable *)&g_mgCoinWC[5] },
    },
    {
        { (struct CoinTable *)&g_mgCoinPC[0], (struct CoinTable *)&g_mgCoinPC[1] },
        { (struct CoinTable *)&g_mgCoinPC[2], (struct CoinTable *)&g_mgCoinPC[3] },
        { (struct CoinTable *)&g_mgCoinPC[4], (struct CoinTable *)&g_mgCoinPC[5] },
    },
    {
        { (struct CoinTable *)&g_mgCoinKP_cc0h0, (struct CoinTable *)&g_mgCoinKP_cc0h1 },
        { (struct CoinTable *)&g_mgCoinKP_cc1h0, (struct CoinTable *)&g_mgCoinKP_cc1h1 },
        { (struct CoinTable *)&g_mgCoinKP_cc2h0, (struct CoinTable *)&g_mgCoinKP_cc2h1 },
    },
    {
        { (struct CoinTable *)&g_mgCoinRB[0], (struct CoinTable *)&g_mgCoinRB[1] },
        { (struct CoinTable *)&g_mgCoinRB[2], (struct CoinTable *)&g_mgCoinRB[3] },
        { (struct CoinTable *)&g_mgCoinRB[4], (struct CoinTable *)&g_mgCoinRB[5] },
    },
    {
        { (struct CoinTable *)&g_mgCoinYI[0], (struct CoinTable *)&g_mgCoinYI[1] },
        { (struct CoinTable *)&g_mgCoinYI[2], (struct CoinTable *)&g_mgCoinYI[3] },
        { (struct CoinTable *)&g_mgCoinYI[4], (struct CoinTable *)&g_mgCoinYI[5] },
    },
    {
        { (struct CoinTable *)&g_mgCoinDN[0], (struct CoinTable *)&g_mgCoinDN[1] },
        { (struct CoinTable *)&g_mgCoinDN[2], (struct CoinTable *)&g_mgCoinDN[3] },
        { (struct CoinTable *)&g_mgCoinDN[4], (struct CoinTable *)&g_mgCoinDN[5] },
    },
};
const float *g_miniGameCourseData[8][3][2] = {
    {
        { g_mgCourseMR_cc0h0, g_mgCourseMR_cc0h1 },
        { g_mgCourseMR_cc1h0, g_mgCourseMR_cc1h1 },
        { g_mgCourseMR_cc2h0, g_mgCourseMR_cc2h1 },
    },
    {
        { (const float *)&g_mgCourseDK[0], (const float *)&g_mgCourseDK[1] },
        { (const float *)&g_mgCourseDK[2], (const float *)&g_mgCourseDK[3] },
        { (const float *)&g_mgCourseDK[4], (const float *)&g_mgCourseDK[5] },
    },
    {
        { 0, 0 },
        { 0, 0 },
        { 0, 0 },
    },
    {
        { 0, 0 },
        { 0, 0 },
        { 0, 0 },
    },
    {
        { (const float *)&g_mgCourseKP_cc0h0, (const float *)&g_mgCourseKP_cc0h1 },
        { (const float *)&g_mgCourseKP_cc1h0, (const float *)&g_mgCourseKP_cc1h1 },
        { (const float *)&g_mgCourseKP_cc2h0, (const float *)&g_mgCourseKP_cc2h1 },
    },
    {
        { (const float *)&g_mgCourseRB_cc0h0, (const float *)&g_mgCourseRB_cc0h1 },
        { (const float *)&g_mgCourseRB_cc1h0, (const float *)&g_mgCourseRB_cc1h1 },
        { (const float *)&g_mgCourseRB_cc2h0, (const float *)&g_mgCourseRB_cc2h1 },
    },
    {
        { &g_mgCourseYI[0], &g_mgCourseYI[1] },
        { &g_mgCourseYI[2], &g_mgCourseYI[3] },
        { &g_mgCourseYI[4], &g_mgCourseYI[5] },
    },
    {
        { &g_mgCourseDN[0], &g_mgCourseDN[1] },
        { &g_mgCourseDN[2], &g_mgCourseDN[3] },
        { &g_mgCourseDN[4], &g_mgCourseDN[5] },
    },
};
/* Cup-to-course helpers for the NokoNoko challenge coin tables. MiniGame
 * emits the card-valid table before the card-invalid table.
 */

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
#include "game/types/clCGame.h"

#include "game/types/clCGameMR.h"

#include "game/types/clCGameDK.h"

#include "game/types/clCGameWC.h"

#include "game/types/clCGamePC.h"

#include "game/types/clCGameKP.h"

#include "game/types/clCGameRB.h"

#include "game/types/clCGameYI.h"

#include "game/types/clCGameDN.h"

static inline int CupIndex(void) {
    int cup = g_cupId;
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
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
        return g_mgTimeLimit[cup][cc][ura];
    }
    return g_mgTimeLimitCard[cup][cc][ura];
}

/* The distance the jump-distance game (clCGameDN) must reach; the table
 * lookup is gone in this build, so it is always 0. */
extern "C" int MiniGame_GetTargetDistance(void) {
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
    case CUP_MR_CHALLENGE:
        return new clCGameMR;
    case CUP_DK_CHALLENGE:
        return new clCGameDK;
    case CUP_WC_CHALLENGE:
        return new clCGameWC;
    case CUP_PC_CHALLENGE:
        return new clCGamePC;
    case CUP_KP_CHALLENGE:
        return new clCGameKP;
    case CUP_RB_CHALLENGE:
        return new clCGameRB;
    case CUP_YI_CHALLENGE:
        return new clCGameYI;
    case CUP_DN_CHALLENGE:
        return new clCGameDN;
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
const float *MiniGame_GetCourseData(void) {
    int course = course_index();
    int half = round_half();
    int cc = g_ccClass;

    if (course < 0 || half < 0 || cc < 0) {
        return 0;
    }
    if (IsCardValid() == 0) {
        return g_miniGameCourseData[course][cc][half];
    } else {
        return g_miniGameCardCourseData[course][cc][half];
    }
}

struct CoinTable *NokoNokoChallenge_GetCoinDivisor(void) {
    int course = course_index();
    int half = round_half();
    int cc = g_ccClass;

    if (course < 0 || half < 0 || cc < 0) {
        return 0;
    }
    return g_nokoNokoCoinTables[course][cc][half];
}

}

/* The static initializer saves r14..r31 with stmw. The step tables are const
 * objects on purpose: stores into a non-const table get a scheduling edge
 * from the stmw and the prologue comes out in another order
 * (docs/regalloc_patterns.md section 121). */

/* The challenge helpers at the start of the file's .text (0x80122BB0..0x80122E80),
 * written last because of -inline deferred: the result handlers, the scene
 * transition and the brake-hold timer every mini-game uses. The timer's
 * literals (.sdata2 0x806D6E40..0x806D6E4C) follow the four end markers
 * above, which puts the timer in this file. */
/* They were written in C, like the rest of the challenge code. */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/types/PlayerData.h"
#include "game/types/RoundResult.h"
#include "game/singleton.h"

extern PlayerData g_playerData;
struct clRankLog;
extern struct clRankLog *g_rankLog;

extern unsigned char RoundCupIsCompleted(void *, int, int, int);
extern void PlayerData_RecordCupClear(void *, int, int, int);
extern void PlayStats_OnMissionResult_Stub(void);
extern void Empty_NokoNokoHook(int, int, int);

int NokoNokoChallenge_TransitionToResult(void) {
    SetSyncTarget(0x34);
    return 0xD;
}

/* Cup number -> index within its group (cups 9+ are the second group). */
static inline int CupIndexOf(int cup) {
    if (cup >= CUP_MR_CHALLENGE) {
        cup -= CUP_MR_CHALLENGE;
    } else {
        cup -= CUP_MR;
    }
    return cup;
}
/* The same index, taken from where the cup is stored. The pointer comes in
 * untyped: the conversion keeps this read apart from the caller's own reads
 * of the cup (the target loads g_cupId again right after the test) and the
 * index is computed in a second register, both arms kept. */
static inline int CupIndexAt(const void *cup) {
    int idx = *(const int *)cup;
    if (idx >= 9) {
        idx -= 9;
    } else {
        idx -= 1;
    }
    return idx;
}
static inline void CheckCard(int round, int cc, int cup) {
    if (cup >= 0 && round >= 0 && cc >= 0) {
        IsCardValid();
    }
}
int NokoNokoChallenge_CalcResultText(void *self, unsigned char goal, int text) {
    struct clRankLog *hook = SINGLETON_INSTANCE(g_rankLog);
    int result = 0;
    int afterFinal = g_roundIndex > 3;
    if (goal) {
        if (CupIndexAt(&g_cupId) >= 0) {
            if (RoundCupIsCompleted(&g_playerData, g_ccClass, g_cupId, afterFinal) == 1) {
                result = 1;
            }
            PlayerData_RecordCupClear(&g_playerData, g_cupId, afterFinal, 1);
        }
        PlayStats_OnMissionResult_Stub();
        CheckCard(g_roundIndex > 3, g_ccClass, CupIndexOf(g_cupId));
        if (hook != 0) {
            Empty_NokoNokoHook((int)hook, 0, text);
        }
    } else {
        PlayerData_RecordCupClear(&g_playerData, g_cupId, afterFinal, 0);
        if (hook != 0) {
            Empty_NokoNokoHook((int)hook, -1, text);
        }
    }
    RoundResult_GetInstance()->challengeGoal = goal;
    return result;
}

/* Win and lose voice per character (.rodata 0x80355840..0x803558A8). */
const int g_nokoNokoResultSounds[13][2] = {
    { 234, 219 }, /* CHARA_MARIO */
    { 255, 249 }, /* CHARA_LUIGI */
    { 268, 270 }, /* CHARA_WARIO */
    { 297, 293 }, /* CHARA_PEACH */
    { 318, 303 }, /* CHARA_BOWSER */
    { 340, 338 }, /* CHARA_TOAD */
    { 361, 345 }, /* CHARA_DK */
    { 382, 367 }, /* CHARA_YOSHI */
    { 403, 397 }, /* CHARA_PACMAN */
    { 424, 420 }, /* CHARA_MSPACMAN */
    { 445, 441 }, /* CHARA_BLINKY */
    { 467, 452 }, /* CHARA_WALUIGI */
    { 488, 473 } /* CHARA_MAMETCH */
};

void NokoNokoChallenge_SaveResult(void *game, int coins, unsigned int won) {
    int characterId = g_characterId;
    if (IsCardValid() == 1) {
        /* With a card, any coin counts as a win: coins > 0. */
        won = ((unsigned int)(-coins & ~coins)) >> 31;
    }
    if ((won & 0xff) == 1) {
        WeatherSystem_OnFinish(1);
        if (g_cupId == CUP_RB_CHALLENGE) {
            ClSound_StopGroup(g_characterId + 9);
        }
        SoundMgr_PlaySE(g_nokoNokoResultSounds[characterId][0]);
    } else {
        WeatherSystem_OnFinish(0);
        if (g_cupId == CUP_RB_CHALLENGE) {
            ClSound_StopGroup(g_characterId + 9);
        }
        SoundMgr_PlaySE(g_nokoNokoResultSounds[characterId][1]);
    }
}

unsigned char NokoNokoChallenge_HandleBrakeInput(struct clCGame *self, unsigned char brake) {
    if (!brake || g_ccClass == CCCLASS_150) {
        self->brakeHoldTime = 0.0f;
        return 0;
    }
    self->brakeHoldTime += 0.016666668f;
    if (self->brakeHoldTime >= 4.0f) {
        self->brakeHoldTime = 4.0f;
        return 1;
    }
    return 0;
}
C_REGION_END
