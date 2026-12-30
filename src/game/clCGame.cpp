/* Mini-game setup: the per-course tables and their lookups, the mini-game base
 * class clCGame, the factory MiniGame_CreateByCupId and the timer lookup. One
 * translation unit: its static initializer (__sinit_clCGame_cpp, the last
 * function) fills the last entry of the 24 step tables, which sit between the
 * first and the second pointer table of this file's .data. Compiled with
 * -inline deferred (base list and vtable come before the factory's jump table
 * in .data), so the functions are written from the last address to the first.
 */
#include "game/SoundIds.h"
#include "game/MiniGame.h"
#include "game/RaceSound.h"
#include "game/GameIds.h"
#include "game/clsound/ClSound.h"
#include "game/clJobRunner.h"
#include "game/types/clCGame.h"
#include "game/types/clCGameMR.h"
#include "game/types/clCGameDK.h"
#include "game/types/clCGameWC.h"
#include "game/types/clCGamePC.h"
#include "game/types/clCGameKP.h"
#include "game/types/clCGameRB.h"
#include "game/types/clCGameYI.h"
#include "game/types/clCGameDN.h"
#include "game/PlayerData.h"
#include "game/types/RoundResult.h"
#include "game/PlayerDataCard.h"
#include "game/types/teSingleton.h"
#include "game/PlayStats.h"
#include "game/RankLog.h"
#include "game/clEnemyParam.h"

#include "game/clGame.h"
#include "game/SpriteGroupCreate.h"
#include "sysdolphin/baselib/fobj.h"
#include "game/types/CoinTable.h"
#include "game/CupRankInline.h"
extern const int g_mgTimeLimitCard[][3][2];
extern const int g_mgTimeLimit[][3][2];

/* The four end markers. Copying one into the last element of a table is not a
 * constant initializer in this compiler, so the 24 tables below live in .data
 * and get their last element from the static initializer. */
extern const MiniGameStep g_miniGameStepEnd0 = { -1, -1 };
extern const MiniGameStep g_miniGameStepEnd1 = { -1, -1 };
extern const MiniGameStep g_miniGameStepEnd2 = { -1, -1 };
extern const MiniGameStep g_miniGameStepEnd3 = { -1, -1 };

/* Defined in .data below; the coin tables point at them. */
extern const MiniGameStep g_miniGameCoinStepsMR0[];
extern const MiniGameStep g_miniGameCoinStepsMR1[];
extern const MiniGameStep g_miniGameCoinStepsMR2[];
extern const MiniGameStep g_miniGameCoinStepsMR3[];
extern const MiniGameStep g_miniGameCoinStepsMR4[];
extern const MiniGameStep g_miniGameCoinStepsMR5[];
extern const MiniGameStep g_miniGameCoinStepsWC0[];
extern const MiniGameStep g_miniGameCoinStepsWC1[];
extern const MiniGameStep g_miniGameCoinStepsWC2[];
extern const MiniGameStep g_miniGameCoinStepsWC3[];
extern const MiniGameStep g_miniGameCoinStepsWC4[];
extern const MiniGameStep g_miniGameCoinStepsWC5[];
extern const MiniGameStep g_miniGameCoinStepsPC0[];
extern const MiniGameStep g_miniGameCoinStepsPC1[];
extern const MiniGameStep g_miniGameCoinStepsPC2[];
extern const MiniGameStep g_miniGameCoinStepsPC3[];
extern const MiniGameStep g_miniGameCoinStepsPC4[];
extern const MiniGameStep g_miniGameCoinStepsPC5[];
extern const MiniGameStep g_miniGameCoinStepsDN0[];
extern const MiniGameStep g_miniGameCoinStepsDN1[];
extern const MiniGameStep g_miniGameCoinStepsDN2[];
extern const MiniGameStep g_miniGameCoinStepsDN3[];
extern const MiniGameStep g_miniGameCoinStepsDN4[];
extern const MiniGameStep g_miniGameCoinStepsDN5[];

/* The timer, card and coin tables the lookups below index. */
/* Per-course parameter records, typed by their readers (DKCourseData,
 * KPCourseData, RIRivalInfo, MRCourseData in game/MiniGame.h). */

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
const MRCourseData g_mgCardMR_cc0h0 = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const MRCourseData g_mgCardMR_cc0h1 = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const MRCourseData g_mgCardMR_cc1h0 = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const MRCourseData g_mgCardMR_cc1h1 = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const MRCourseData g_mgCardMR_cc2h0 = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const MRCourseData g_mgCardMR_cc2h1 = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const DKCourseData g_mgCardDK[6] = {
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 }
};
const KPCourseData g_mgCardKP_cc0h0 = { 0, 6.0f, 70, 120, 0 };
const KPCourseData g_mgCardKP_cc0h1 = { 0, 5.0f, 60, 120, 0 };
const KPCourseData g_mgCardKP_cc1h0 = { 0, 6.0f, 50, 120, 0 };
const KPCourseData g_mgCardKP_cc1h1 = { 0, 5.0f, 40, 120, 0 };
const KPCourseData g_mgCardKP_cc2h0 = { 0, 6.0f, 50, 120, 1 };
const KPCourseData g_mgCardKP_cc2h1 = { 0, 5.0f, 40, 120, 1 };
const RIRivalInfo g_mgCardRB_cc0h0 = { 0, 3.0f, 0.8f, 0.85f, 0.95f, 60, 60, { 1, 2, 3 }, { 2, 1, 3 } };
const RIRivalInfo g_mgCardRB_cc0h1 = { 0, 4.5f, 0.9f, 1.0f, 1.0f, 30, 30, { 1, 3, 2 }, { 2, 1, 3 } };
const RIRivalInfo g_mgCardRB_cc1h0 = { 0, 3.0f, 0.9f, 1.0f, 1.0f, 45, 30, { 1, 2, 3 }, { 2, 1, 3 } };
const RIRivalInfo g_mgCardRB_cc1h1 = { 0, 4.5f, 0.95f, 1.0f, 1.0f, 30, 30, { 1, 3, 2 }, { 2, 1, 3 } };
const RIRivalInfo g_mgCardRB_cc2h0 = { 0, 3.0f, 0.9f, 1.0f, 1.0f, 30, 30, { 1, 2, 3 }, { 2, 1, 3 } };
const RIRivalInfo g_mgCardRB_cc2h1 = { 0, 4.5f, 0.95f, 1.0f, 1.0f, 15, 30, { 1, 3, 2 }, { 2, 1, 3 } };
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

/* The KP rows are read through g_miniGameCoinTables as CoinTable::byCount. */
const int g_mgCoinKP_cc0h0[4] = {
    3, 6, 9, 15
};
const int g_mgCoinKP_cc0h1[4] = {
    3, 6, 9, 15
};
const int g_mgCoinKP_cc1h0[4] = {
    3, 6, 9, 15
};
const int g_mgCoinKP_cc1h1[4] = {
    3, 6, 9, 15
};
const int g_mgCoinKP_cc2h0[4] = {
    3, 6, 9, 15
};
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
    g_miniGameCoinStepsMR0,
    g_miniGameCoinStepsMR1,
    g_miniGameCoinStepsMR2,
    g_miniGameCoinStepsMR3,
    g_miniGameCoinStepsMR4,
    g_miniGameCoinStepsMR5
};
const MiniGameStep *const g_mgCoinWC[6] = {
    g_miniGameCoinStepsWC0,
    g_miniGameCoinStepsWC1,
    g_miniGameCoinStepsWC2,
    g_miniGameCoinStepsWC3,
    g_miniGameCoinStepsWC4,
    g_miniGameCoinStepsWC5
};
const MiniGameStep *const g_mgCoinPC[6] = {
    g_miniGameCoinStepsPC0,
    g_miniGameCoinStepsPC1,
    g_miniGameCoinStepsPC2,
    g_miniGameCoinStepsPC3,
    g_miniGameCoinStepsPC4,
    g_miniGameCoinStepsPC5
};
const MiniGameStep *const g_mgCoinDN[6] = {
    g_miniGameCoinStepsDN0,
    g_miniGameCoinStepsDN1,
    g_miniGameCoinStepsDN2,
    g_miniGameCoinStepsDN3,
    g_miniGameCoinStepsDN4,
    g_miniGameCoinStepsDN5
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
const MRCourseData g_mgCourseMR_cc0h0 = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const MRCourseData g_mgCourseMR_cc0h1 = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const MRCourseData g_mgCourseMR_cc1h0 = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const MRCourseData g_mgCourseMR_cc1h1 = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const MRCourseData g_mgCourseMR_cc2h0 = {
    0.34f, 0.45f, 0.74f, 0.1f, 0.98f, 0.98f
};
const MRCourseData g_mgCourseMR_cc2h1 = {
    0.25f, 0.45f, 0.78f, 0.1f, 0.98f, 0.9f
};
const DKCourseData g_mgCourseDK[6] = {
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 },
    { 0.5f, 15 },
    { 1.0f, 15 }
};
const KPCourseData g_mgCourseKP_cc0h0 = { 0, 6.0f, 70, 120, 0 };
const KPCourseData g_mgCourseKP_cc0h1 = { 0, 5.0f, 60, 120, 0 };
const KPCourseData g_mgCourseKP_cc1h0 = { 0, 6.0f, 50, 120, 0 };
const KPCourseData g_mgCourseKP_cc1h1 = { 0, 5.0f, 40, 120, 0 };
const KPCourseData g_mgCourseKP_cc2h0 = { 0, 6.0f, 50, 120, 1 };
const KPCourseData g_mgCourseKP_cc2h1 = { 0, 5.0f, 40, 120, 1 };
const RIRivalInfo g_mgCourseRB_cc0h0 = { 0, 3.0f, 0.65f, 0.75f, 0.85f, 180, 60, { 1, 2, 3 }, { 3, 1, 2 } };
const RIRivalInfo g_mgCourseRB_cc0h1 = { 0, 4.5f, 0.7f, 0.75f, 0.92f, 90, 60, { 1, 3, 2 }, { 1, 3, 2 } };
const RIRivalInfo g_mgCourseRB_cc1h0 = { 0, 3.0f, 0.75f, 0.95f, 0.95f, 90, 60, { 1, 2, 3 }, { 2, 3, 1 } };
const RIRivalInfo g_mgCourseRB_cc1h1 = { 0, 4.5f, 0.8f, 1.0f, 1.0f, 60, 60, { 1, 3, 2 }, { 1, 3, 2 } };
const RIRivalInfo g_mgCourseRB_cc2h0 = { 0, 3.0f, 0.85f, 1.0f, 1.0f, 90, 60, { 1, 2, 3 }, { 2, 3, 1 } };
const RIRivalInfo g_mgCourseRB_cc2h1 = { 0, 4.5f, 0.9f, 1.0f, 1.0f, 60, 60, { 1, 3, 2 }, { 1, 3, 2 } };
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

const void *g_miniGameCardCourseData[8][3][2] = {
    {
        { &g_mgCardMR_cc0h0, &g_mgCardMR_cc0h1 },
        { &g_mgCardMR_cc1h0, &g_mgCardMR_cc1h1 },
        { &g_mgCardMR_cc2h0, &g_mgCardMR_cc2h1 }
    },
    {
        { &g_mgCardDK[0], &g_mgCardDK[1] },
        { &g_mgCardDK[2], &g_mgCardDK[3] },
        { &g_mgCardDK[4], &g_mgCardDK[5] }
    },
    {
        { 0, 0 },
        { 0, 0 },
        { 0, 0 }
    },
    {
        { 0, 0 },
        { 0, 0 },
        { 0, 0 }
    },
    {
        { &g_mgCardKP_cc0h0, &g_mgCardKP_cc0h1 },
        { &g_mgCardKP_cc1h0, &g_mgCardKP_cc1h1 },
        { &g_mgCardKP_cc2h0, &g_mgCardKP_cc2h1 }
    },
    {
        { &g_mgCardRB_cc0h0, &g_mgCardRB_cc0h1 },
        { &g_mgCardRB_cc1h0, &g_mgCardRB_cc1h1 },
        { &g_mgCardRB_cc2h0, &g_mgCardRB_cc2h1 }
    },
    {
        { &g_mgCardYI[0], &g_mgCardYI[1] },
        { &g_mgCardYI[2], &g_mgCardYI[3] },
        { &g_mgCardYI[4], &g_mgCardYI[5] }
    },
    {
        { &g_mgCardDN[0], &g_mgCardDN[1] },
        { &g_mgCardDN[2], &g_mgCardDN[3] },
        { &g_mgCardDN[4], &g_mgCardDN[5] }
    }
};

/* Coin step tables, {threshold, coins} pairs ending in a {-1, -1} sentinel,
 * reached through g_miniGameCoinTables: the ball's way (MR), the seconds taken
 * (WC, PC) or the distance jumped (DN). A challenge's six tables, one per class
 * and course, are the same. */
extern const MiniGameStep g_miniGameCoinStepsMR0[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 },
    { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsMR1[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 },
    { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsMR2[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 },
    { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsMR3[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 },
    { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsMR4[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 },
    { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsMR5[6] = { { 20, 2 }, { 40, 4 }, { 60, 6 }, { 80, 10 },
    { 100, 15 }, g_miniGameStepEnd0 };
extern const MiniGameStep g_miniGameCoinStepsWC0[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 },
    g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsWC1[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 },
    g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsWC2[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 },
    g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsWC3[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 },
    g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsWC4[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 },
    g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsWC5[5] = { { 15, 15 }, { 20, 10 }, { 25, 6 }, { 30, 3 },
    g_miniGameStepEnd2 };
extern const MiniGameStep g_miniGameCoinStepsPC0[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 },
    g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsPC1[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 },
    g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsPC2[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 },
    g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsPC3[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 },
    g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsPC4[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 },
    g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsPC5[5] = { { 30, 15 }, { 35, 10 }, { 40, 6 }, { 45, 3 },
    g_miniGameStepEnd1 };
extern const MiniGameStep g_miniGameCoinStepsDN0[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 },
    { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsDN1[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 },
    { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsDN2[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 },
    { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsDN3[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 },
    { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsDN4[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 },
    { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
extern const MiniGameStep g_miniGameCoinStepsDN5[7] = { { 1, 2 }, { 30, 4 }, { 40, 6 }, { 50, 8 },
    { 60, 10 }, { 70, 15 }, g_miniGameStepEnd3 };
const void *g_miniGameCoinTables[8][3][2] = {
    {
        { &g_mgCoinMR[0], &g_mgCoinMR[1] },
        { &g_mgCoinMR[2], &g_mgCoinMR[3] },
        { &g_mgCoinMR[4], &g_mgCoinMR[5] },
    },
    {
        { &g_mgCoinDK[0], &g_mgCoinDK[1] },
        { &g_mgCoinDK[2], &g_mgCoinDK[3] },
        { &g_mgCoinDK[4], &g_mgCoinDK[5] },
    },
    {
        { &g_mgCoinWC[0], &g_mgCoinWC[1] },
        { &g_mgCoinWC[2], &g_mgCoinWC[3] },
        { &g_mgCoinWC[4], &g_mgCoinWC[5] },
    },
    {
        { &g_mgCoinPC[0], &g_mgCoinPC[1] },
        { &g_mgCoinPC[2], &g_mgCoinPC[3] },
        { &g_mgCoinPC[4], &g_mgCoinPC[5] },
    },
    {
        { &g_mgCoinKP_cc0h0, &g_mgCoinKP_cc0h1 },
        { &g_mgCoinKP_cc1h0, &g_mgCoinKP_cc1h1 },
        { &g_mgCoinKP_cc2h0, &g_mgCoinKP_cc2h1 },
    },
    {
        { &g_mgCoinRB[0], &g_mgCoinRB[1] },
        { &g_mgCoinRB[2], &g_mgCoinRB[3] },
        { &g_mgCoinRB[4], &g_mgCoinRB[5] },
    },
    {
        { &g_mgCoinYI[0], &g_mgCoinYI[1] },
        { &g_mgCoinYI[2], &g_mgCoinYI[3] },
        { &g_mgCoinYI[4], &g_mgCoinYI[5] },
    },
    {
        { &g_mgCoinDN[0], &g_mgCoinDN[1] },
        { &g_mgCoinDN[2], &g_mgCoinDN[3] },
        { &g_mgCoinDN[4], &g_mgCoinDN[5] },
    },
};
const void *g_miniGameCourseData[8][3][2] = {
    {
        { &g_mgCourseMR_cc0h0, &g_mgCourseMR_cc0h1 },
        { &g_mgCourseMR_cc1h0, &g_mgCourseMR_cc1h1 },
        { &g_mgCourseMR_cc2h0, &g_mgCourseMR_cc2h1 },
    },
    {
        { &g_mgCourseDK[0], &g_mgCourseDK[1] },
        { &g_mgCourseDK[2], &g_mgCourseDK[3] },
        { &g_mgCourseDK[4], &g_mgCourseDK[5] },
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
        { &g_mgCourseKP_cc0h0, &g_mgCourseKP_cc0h1 },
        { &g_mgCourseKP_cc1h0, &g_mgCourseKP_cc1h1 },
        { &g_mgCourseKP_cc2h0, &g_mgCourseKP_cc2h1 },
    },
    {
        { &g_mgCourseRB_cc0h0, &g_mgCourseRB_cc0h1 },
        { &g_mgCourseRB_cc1h0, &g_mgCourseRB_cc1h1 },
        { &g_mgCourseRB_cc2h0, &g_mgCourseRB_cc2h1 },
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

/* The course row of the mini-game tables for the current cup (ura cups
 * 9.. share the rows of cups 1..). */
static int course_index() {
    int course = g_cupId;
    if (course >= 9) {
        course -= 9;
    } else {
        course--;
    }
    return course;
}

static int CupIndex() {
    int cup = g_cupId;
    ToCupRankColumn(cup);
    return cup;
}

/* clCGame, the mini-game base class: its destructor is the key function;
 * Update and Draw are empty. The unit is compiled with -inline deferred, so
 * the definitions below run from the last address to the first. */
void clCGame::Draw() {}

int clCGame::Update() {}

/* The challenge time limit by cup, class and ura course, from the card
 * table when playing with a card. 0 when any of them is unknown. */
int MiniGame_GetTimerValue() {
    int cup = CupIndex();
    int ura = IsUraCourseFromSubMode();
    int cc = g_ccClass;
    if (cup < 0 || ura < 0 || cc < 0) {
        return 0;
    }
    if (IsCardPlayAvailable() == 0) {
        return g_mgTimeLimit[cup][cc][ura];
    }
    return g_mgTimeLimitCard[cup][cc][ura];
}

/* The distance the jump-distance game (clCGameDN) must reach; the table
 * lookup is gone in this build, so it is always 0. */
int MiniGame_GetTargetDistance() {
    if (CupIndex() < 0 || IsUraCourseFromSubMode() < 0) {
        return 0;
    }
    return 0;
}

int IsUraCourseFromSubMode() {
    return g_roundIndex > ROUND_INDEX_LAST_NORMAL ? 1 : 0;
}

/* The mini-game of the current challenge cup (short course, variant 0). */
clJobRunner *MiniGame_CreateByCupId() {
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

/* The mini-game's course data for the cup, class and ura course, from the card
 * play table when cards are in use. */
const void *MiniGame_GetCourseData() {
    int course = course_index();
    int ura = IsUraCourseFromSubMode();
    int cc = g_ccClass;

    if (course < 0 || ura < 0 || cc < 0) {
        return 0;
    }
    if (IsCardPlayAvailable() == 0) {
        return g_miniGameCourseData[course][cc][ura];
    }
    return g_miniGameCardCourseData[course][cc][ura];
}

union CoinTable *MiniGame_GetCoinTable() {
    int course = course_index();
    int ura = IsUraCourseFromSubMode();
    int cc = g_ccClass;

    if (course < 0 || ura < 0 || cc < 0) {
        return 0;
    }
    return (union CoinTable *)g_miniGameCoinTables[course][cc][ura];
}

/* The static initializer saves r14..r31 with stmw. The step tables are const
 * objects on purpose: stores into a non-const table get a scheduling edge
 * from the stmw and the prologue comes out in another order
 * (docs/regalloc_patterns.md section 121). */

/* card2.cpp; no header declares it */
extern "C" void PlayerData_RecordCupClear(PlayerData *self, int cup, int ura, unsigned char update);

/* The challenge helpers at the start of the file's .text, written last because
 * of -inline deferred: the result handlers, the scene transition and the
 * brake-hold timer every mini-game uses. The timer's literals follow the four
 * end markers above, which puts the timer in this file. */
int clCGame::TransitionToResult() {
    SetSyncTarget(SYNC_PLAY_END);
    return SCENE_RESULT;
}

/* Cup number -> index within its group (cups 9+ are the second group). */
static int CupIndexOf(int cup) {
    ToCupRankColumn(cup);
    return cup;
}

/* The same index, taken from where the cup is stored. The pointer is const
 * itself, which keeps this read apart from the caller's own reads of the
 * cup. */
static int CupIndexAt(const int *const cup) {
    int idx = *cup;
    if (idx >= 9) {
        idx -= 9;
    } else {
        idx--;
    }
    return idx;
}

static void CheckCard(int round, int cc, int cup) {
    if (cup >= 0 && round >= 0 && cc >= 0) {
        IsCardPlayAvailable();
    }
}

/* Records the challenge's result on the card: a cleared challenge marks the
 * cup cleared, returning 1 when it already was, and checks the card; a
 * failed one records the attempt. Also tells the round result whether the
 * goal was reached. */
int clCGame::RecordResult(unsigned char goal, int text) {
    clRankLog *hook = teSingleton<clRankLog>::GetInstance();
    int result = 0;
    int afterFinal = IsUraCourseFromSubMode();
    if (goal) {
        if (CupIndexAt(&g_cupId) >= 0) {
            if (g_playerData.RoundCupIsCompleted(g_ccClass, g_cupId, afterFinal) == 1) {
                result = 1;
            }
            PlayerData_RecordCupClear(&g_playerData, g_cupId, afterFinal, 1);
        }
        PlayStats_OnMissionResult_Stub();
        CheckCard(IsUraCourseFromSubMode(), g_ccClass, CupIndexOf(g_cupId));
        if (hook != 0) {
            hook->NokoNokoHook(0, text);
        }
    } else {
        PlayerData_RecordCupClear(&g_playerData, g_cupId, afterFinal, 0);
        if (hook != 0) {
            hook->NokoNokoHook(-1, text);
        }
    }
    RoundResult_GetInstance()->challengeGoal = goal;
    return result;
}

/* Win and lose voice per character. */
const int g_miniGameResultSounds[CHARA_COUNT][2] = {
    { SE_VOICE_MARIO + 19, SE_VOICE_MARIO + 4 },
    { SE_VOICE_LUIGI + 19, SE_VOICE_LUIGI + 13 },
    { SE_VOICE_WARIO + 11, SE_VOICE_WARIO + 13 },
    { SE_VOICE_PEACH + 19, SE_VOICE_PEACH + 15 },
    { SE_VOICE_BOWSER + 19, SE_VOICE_BOWSER + 4 },
    { SE_VOICE_TOAD + 19, SE_VOICE_TOAD + 17 },
    { SE_VOICE_DK + 19, SE_VOICE_DK + 3 },
    { SE_VOICE_YOSHI + 19, SE_VOICE_YOSHI + 4 },
    { SE_VOICE_PACMAN + 19, SE_VOICE_PACMAN + 13 },
    { SE_VOICE_MSPACMAN + 19, SE_VOICE_MSPACMAN + 15 },
    { SE_VOICE_BLINKY + 19, SE_VOICE_BLINKY + 15 },
    { SE_VOICE_WALUIGI + 19, SE_VOICE_WALUIGI + 4 },
    { SE_VOICE_MAMETCH + 19, SE_VOICE_MAMETCH + 4 }
};

static void PlayFinishSounds(int character, int won) {
    RaceSound_OnFinish(won);
    if (g_cupId == CUP_RB_CHALLENGE) {
        clSound::stopGroup(g_characterId + 9);
    }
    SoundMgr_PlaySE(g_miniGameResultSounds[character][won ? 0 : 1]);
}

/* Plays the finish sounds for a win or a loss (PlayFinishSounds); with a
 * card any coins count as a win. Nothing is saved here. */
void clCGame::PlayResultSounds(int coins, bool won) {
    int characterId = g_characterId;
    if (IsCardPlayAvailable() == 1) {
        /* With a card, any coin counts as a win: coins > 0. */
        won = coins > 0;
    }
    if (won == true) {
        PlayFinishSounds(characterId, 1);
    } else {
        PlayFinishSounds(characterId, 0);
    }
}

/* 1 once the brake has been held for 4 seconds (never in 150cc); letting
 * go starts the count again. */
unsigned char clCGame::HandleBrakeInput(bool brake) {
    if (!brake || g_ccClass == CCCLASS_150) {
        brakeHoldTime = 0.0f;
        return 0;
    }
    brakeHoldTime += 1.0f / 60.0f;
    if (brakeHoldTime >= 4.0f) {
        brakeHoldTime = 4.0f;
        return 1;
    }
    return 0;
}
