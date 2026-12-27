/*
 * imamura/CoinMilage.cpp (by its own debug string), 0x802161C4..
 * 0x802170F0: the coin bonus getters and the coin milestone unlock check
 * (each milestone is a mileage threshold that can unlock an item for the
 * current character), the post-race coin reward calculation, the coin
 * ticket / milestone table lookups and their static initializer.
 *
 * One unit: the static initializer ends it, and the debug string of
 * CheckCoinMilestones comes after the reward tables in .rodata.
 */

#include "game/types/text_word.h"
#include "game/GameIds.h"
#include "game/clGame.h"
#include "game/CoinMilestone.h"
#include "game/FlowScene.h"
#include "game/types/clYTaskInterface.h"
#include "game/types/CoinTimeTable.h"

/* The reward tables and the time trial records (the constant pool of
 * CalcEarnedCoins), defined first: the debug string of CheckCoinMilestones
 * comes after them in .rodata. */
extern "C" {

/* Display colour and coin milestone scale pairs preceding the reward tables. */
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
#include "game/speed_curves.h"
static const int kCoinGoalBonus[3] = {
    5, 5, 5,
};
/* By class (150cc after the first 150cc race in the last row), then rank. */
static const int kPositionGP[4][4] = {
    { 10, 8, 6, 5 },
    { 10, 8, 6, 5 },
    { 10, 8, 6, 5 },
    { 10, 8, 6, 5 },
};
static const int kPositionVS[3][4] = {
    { 20, 15, 12, 10 },
    { 20, 15, 12, 10 },
    { 20, 15, 12, 10 },
};
static const int kTaTimeBonus100cc[4] = {
    20, 15, 12, 10,
};
static const int kTaTimeBonus150cc[4] = {
    25, 20, 15, 10,
};
static const int kPerfectBonus[3] = {
    10, 10, 10,
};
/* By cup, short and long. */
static const float kParTime[8][2] = {
    { 114.0f, 116.0f }, { 126.0f, 117.0f }, { 117.0f, 142.0f }, { 125.0f, 150.0f },
    { 130.0f, 157.0f }, { 137.0f, 144.0f }, { 135.0f, 132.0f }, { 144.0f, 142.0f },
};
extern const int g_coinMilestoneCharas[13] = { 0, 3, 6, 9, 11, 7, 4, 12, 8, 10, 2, 5, 1 };
extern const int g_coinMilestoneTickets[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
extern const int g_coinTicketAnimIds[10] = { 3140, 3136, 3135, 3137, 3138, 3141, 3143, 3139, 3144, 3142 };
extern const char kTicketChonmage[12] = "ちょんまげ";
extern const char kTicketWanted[16] = "ウォンテッド";
extern const char kTicketGeisha[12] = "げいしゃ";
extern const char kTicketKaizoku[12] = "かいぞく";
extern const char kTicketKumachan[12] = "くまちゃん";
extern const char kTicketNekomimi[12] = "ネコミミ";
extern const char kTicketMagician[12] = "マジシャン";
extern const char kTicketKyouryuu[16] = "きょうりゅう";
static const CoinTimeTable kTimesFwdShort = {{
    { { 0, "ta_mr_short.bin", 7128, 117.0f }, { 1, "ta_mr_long.bin", 7192, 118.0f } },
    { { 6, "ta_dk_short.bin", 6653, 111.0f }, { 6, "ta_dk_long.bin", 6976, 120.0f } },
    { { 2, "ta_wc_short.bin", 7052, 119.0f }, { 2, "ta_wc_long.bin", 8605, 144.0f } },
    { { 8, "ta_pc_short.bin", 7793, 127.0f }, { 8, "ta_pc_long.bin", 8983, 150.0f } },
    { { 4, "ta_kp_short.bin", 7730, 130.0f }, { 4, "ta_kp_long.bin", 7086, 119.0f } },
    { { 3, "ta_rb_short.bin", 8575, 140.0f }, { 10, "ta_rb_long.bin", 8784, 147.0f } },
    { { 3, "ta_yi_short.bin", 8575, 140.0f }, { 10, "ta_rb_long.bin", 8784, 147.0f } },
    { { 3, "ta_rb_short.bin", 8575, 140.0f }, { 10, "ta_rb_long.bin", 8784, 147.0f } },
}};
static const CoinTimeTable kTimesFwd = {{
    { { 0, "ta_mr_short.bin", 7443, 122.1f }, { 1, "ta_mr_long.bin", 7714, 126.5f } },
    { { 10, "ta_dk_short.bin", 6472, 105.9f }, { 8, "ta_dk_long.bin", 7686, 126.1f } },
    { { 2, "ta_wc_short.bin", 7847, 128.7f }, { 12, "ta_wc_long.bin", 7876, 129.2f } },
    { { 8, "ta_pc_short.bin", 7373, 120.8f }, { 9, "ta_pc_long.bin", 8542, 140.3f } },
    { { 7, "ta_kp_short.bin", 7400, 121.3f }, { 3, "ta_kp_long.bin", 8932, 146.8f } },
    { { 11, "ta_rb_short.bin", 9052, 148.8f }, { 5, "ta_rb_long.bin", 9548, 154.1f } },
    { { 4, "ta_yi_short.bin", 7528, 123.4f }, { 2, "ta_yi_long.bin", 8170, 132.0f } },
    { { 0, "ta_dn_short.bin", 7746, 127.1f }, { 4, "ta_dn_long.bin", 7580, 125.3f } },
}};
static const CoinTimeTable kTimesRevShort = {{
    { { 0, "ta_mr_shortR.bin", 7146, 117.5f }, { 1, "ta_mr_longR.bin", 7316, 118.5f } },
    { { 6, "ta_dk_shortR.bin", 6748, 112.0f }, { 6, "ta_dk_longR.bin", 7067, 119.5f } },
    { { 2, "ta_wc_shortR.bin", 7143, 118.5f }, { 2, "ta_wc_longR.bin", 8652, 142.0f } },
    { { 8, "ta_pc_shortR.bin", 7727, 127.0f }, { 8, "ta_pc_longR.bin", 9021, 152.0f } },
    { { 4, "ta_kp_shortR.bin", 7880, 130.5f }, { 4, "ta_kp_longR.bin", 7216, 118.5f } },
    { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
    { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
    { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
}};
static const CoinTimeTable kTimesRev = {{
    { { 6, "ta_mr_shortR.bin", 7503, 123.1f }, { 1, "ta_mr_longR.bin", 7627, 125.1f } },
    { { 7, "ta_dk_shortR.bin", 6487, 106.1f }, { 12, "ta_dk_longR.bin", 7626, 125.1f } },
    { { 6, "ta_wc_shortR.bin", 7929, 130.1f }, { 5, "ta_wc_longR.bin", 7818, 131.3f } },
    { { 3, "ta_pc_shortR.bin", 7526, 123.4f }, { 10, "ta_pc_longR.bin", 8630, 141.8f } },
    { { 10, "ta_kp_shortR.bin", 7372, 120.8f }, { 12, "ta_kp_longR.bin", 8836, 145.2f } },
    { { 9, "ta_rb_shortR.bin", 9018, 148.2f }, { 7, "ta_rb_longR.bin", 9888, 162.7f } },
    { { 2, "ta_yi_shortR.bin", 7558, 123.9f }, { 4, "ta_yi_longR.bin", 8199, 134.6f } },
    { { 11, "ta_dn_shortR.bin", 7708, 126.4f }, { 0, "ta_dn_longR.bin", 7687, 126.1f } },
}};
/* Ticket label per kind, [i][isEnglishVersion()]. */
extern "C" const char *g_coinTicketTexts[10][2] = {
    { kTicketChonmage, "Special" },
    { kTicketWanted, "Special" },
    { "アフロ", "Special" },
    { kTicketGeisha, "Special" },
    { kTicketKaizoku, "Special" },
    { "かぶと", "Special" },
    { kTicketKumachan, "Special" },
    { kTicketNekomimi, "Special" },
    { kTicketMagician, "Special" },
    { kTicketKyouryuu, "Special" },
};
} /* extern "C" */

#include "game/types/PlayerData.h"
extern "C" {

/* The bonuses of the last race; -1 = not awarded. */
int g_coinGoalBonus = -1;
int positionBonus = -1;
int g_extraCoinsToAdd = -1;
int g_taTimeBonus = -1;
int g_taExtraBonus = -1;
int g_coinMilestoneRewardPos;
int g_earnedCoins;
int baseCoins;
int g_coinMilageBeforeRace;

extern int g_coinMilestoneRewards[57];

#include "game/PlayerData.h"
#include "game/CardReward.h"
#include "game/Debug.h"

} /* extern "C" */

#include "game/types/RoundResult.h"
#include "game/types/RankSlot.h"

extern "C" {

/* no unit defines the race timers yet (docs/open_work.md) */
#include "game/types/RaceHud_support.h"
#include "game/RoundResult.h"

static inline int TimeRank(float d) {
    if (d < 0.0f) {
        return 0;
    }
    if (d < 5.0f) {
        return 1;
    }
    if (d < 10.0f) {
        return 2;
    }
    return 3;
}

static inline int CourseClearIndex(int course, int reverse, int isLong) { return isLong + course * 4 + reverse * 2; }

static inline unsigned char IsCourseCleared(int index) { return (&g_playerData.completed[1][0][0])[index]; }

} /* extern "C" */

/* The coin ticket and milestone tables and their lookups. */
/* --- owned .data 0x804EDB40..0x804EDB90 (tools/own_data.py) --- */
#include "game/types/CoinTimeTable.h"

extern "C" {

void CheckCoinMilestones(PlayerData *playerData, int add);

/* The functions stand highest address first: the file is built with
 * -inline deferred,auto, which generates them last definition first, and
 * CheckCoinMilestones expands CoinMilestone_FindIndex and CoinMilestone_Get
 * by itself. */

CoinMilestone *CoinMilestone_Get(int i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 93) {
        return 0;
    }
    return &g_coinMilestones[i];
}

int CoinMilestone_FindIndex(int mileage) {
    int i;
    for (i = 0; i < 93; i++) {
        if (mileage < g_coinMilestones[i].threshold) {
            return i;
        }
    }
    return -1;
}

int CoinMilestone_GetTicket(int i) { return g_coinMilestoneTickets[i]; }

int CoinMilestone_GetChara(int i) { return g_coinMilestoneCharas[i]; }

const char *CoinTicket_GetText(int i) { return g_coinTicketTexts[i][isEnglishVersion()]; }

int CoinTicket_GetAnimId(int i) { return g_coinTicketAnimIds[i]; }

int CalcEarnedCoins(void) {
    int cc;
    int rank;
    int i;
    int mode;

    g_earnedCoins = 0;
    baseCoins = 0;
    g_coinGoalBonus = 0;
    positionBonus = -1;
    g_extraCoinsToAdd = -1;
    g_taTimeBonus = -1;
    g_taExtraBonus = -1;
    g_coinMilageBeforeRace = GetCoinMilage(&g_playerData);
    cc = g_ccClass;
    baseCoins = RoundResult_GetInstance()->coins;
    g_coinGoalBonus = 0;
    {
        RoundResult *r = RoundResult_GetInstance();
        if (r->coins >= r->coinGoal) {
            g_coinGoalBonus = kCoinGoalBonus[cc];
        }
    }
    rank = 3;
    for (i = 0; i < 3; i++) {
        if (RankSlot_GetByIndex(i)->active == 1) {
            rank = i;
        }
    }
    mode = g_gameMode;
    if (mode == GAMEMODE_GP) {
        int c = cc;
        if (cc == CCCLASS_150 && g_cc150RaceCount > 0) {
            c = 3;
        }
        positionBonus = kPositionGP[c][rank];
    } else if (mode == GAMEMODE_VS) {
        positionBonus = kPositionVS[cc][rank];
    }
    if (mode == GAMEMODE_TA && cc == CCCLASS_100) {
        int k = TimeRank(g_totalRaceTime - kParTime[g_cupId - 1][g_longRoundFlag]);
        if (!g_raceEnded) {
            k = 3;
        }
        g_taTimeBonus = kTaTimeBonus100cc[k];
    }
    if (mode == GAMEMODE_TA && cc == CCCLASS_150) {
        CoinTimeTable fwd = kTimesFwd;
        CoinTimeTable rev = kTimesRev;
        const CoinTimeEntry *t;
        int k;
        if (g_reverseRoundFlag == 0) {
            t = &fwd.t[g_cupId - 1][g_longRoundFlag];
        } else {
            t = &rev.t[g_cupId - 1][g_longRoundFlag];
        }
        k = TimeRank(g_totalRaceTime - t->time);
        if (!g_raceEnded) {
            k = 3;
        }
        g_taTimeBonus = kTaTimeBonus150cc[k];
        if (!RoundResult_GetInstance()->firstClear) {
            if (IsCourseCleared(CourseClearIndex(g_cupId - 1, g_reverseRoundFlag, g_longRoundFlag)) == 1) {
                g_taExtraBonus = RankSlot_GetByIndex(0)->active ? kPerfectBonus[cc] : 0;
            }
        }
    }
    g_earnedCoins = baseCoins + g_coinGoalBonus;
    if (positionBonus >= 0) {
        g_earnedCoins += positionBonus;
    }
    if (g_taTimeBonus >= 0) {
        g_earnedCoins += g_taTimeBonus;
    }
    if (g_taExtraBonus >= 0) {
        g_earnedCoins += g_taExtraBonus;
    }
}

void AddCoinsFromExtraStage(void) {
    int total;
    if (g_extraCoinsToAdd < 0) {
        g_extraCoinsToAdd = 0;
    }
    total = g_earnedCoins;
    total += g_extraCoinsToAdd;
    g_earnedCoins = total;
}

void CheckEarnedCoinMilestones(PlayerData *playerData) { CheckCoinMilestones(playerData, g_earnedCoins); }

void CheckCoinMilestones(PlayerData *playerData, int add) {
    int i;
    int count;
    int end;
    int index;
    CoinMilestone *m;
    int mileage;

    for (i = 0; i < 57; i++) {
        g_coinMilestoneRewards[i] = -1;
    }
    g_coinMilestoneRewardPos = 0;
    count = 0;
    end = add + GetCoinMilage(playerData);
    index = CoinMilestone_FindIndex(GetCoinMilage(playerData));
    m = CoinMilestone_Get(index);
    if (m == 0) {
        return;
    }
    for (mileage = GetCoinMilage(playerData); mileage <= end; mileage++) {
        if (mileage >= m->threshold) {
            if (m->type == 1) {
                int id;
                CardReward_PickForCategory(g_characterId);
                id = CardReward_GetPicked();
                if (id < 0) {
                    id = 0;
                    DebugPrintf("Get item error!! Milage coin is %d  - imamura/CoinMilage.cpp , %d\n", mileage, 323);
                } else {
                    playerData->GrantItem(id, 1);
                }
                g_coinMilestoneRewards[count++] = id;
            }
            m = CoinMilestone_Get(++index);
            if (m == 0) {
                return;
            }
        }
    }
    g_coinMilestoneRewards[count] = -1;
}

int CoinMilestone_PopUnlocked(void) {
    if (g_coinMilestoneRewardPos >= 56) {
        return -1;
    }
    return g_coinMilestoneRewards[g_coinMilestoneRewardPos++];
}

int GetEarnedCoins(void) { return g_earnedCoins; }

int GetBaseCoins(void) { return baseCoins; }

int GetCoinGoalBonus(void) { return g_coinGoalBonus; }

int GetPositionBonus(void) { return positionBonus; }

int GetCoinCount(void) { return g_extraCoinsToAdd; }

int GetTaTimeBonus(void) { return g_taTimeBonus; }

int GetTaExtraBonus(void) { return g_taExtraBonus; }

int GetCoinMilageBeforeRace(void) { return g_coinMilageBeforeRace; }
void SetCoinCount(int n) { g_extraCoinsToAdd = n; }

/* The milestone table (type 0..4, param = index within the type). Its
 * entries are constructed, so the compiler fills it from the unit's static
 * initializer. */
CoinMilestone g_coinMilestones[93] = {
    CoinMilestone(30, 3, 0),
    CoinMilestone(70, 0, 0),
    CoinMilestone(110, 1, 0),
    CoinMilestone(150, 3, 1),
    CoinMilestone(190, 1, 1),
    CoinMilestone(230, 1, 2),
    CoinMilestone(270, 3, 2),
    CoinMilestone(310, 0, 1),
    CoinMilestone(350, 1, 3),
    CoinMilestone(390, 3, 3),
    CoinMilestone(430, 1, 4),
    CoinMilestone(470, 1, 5),
    CoinMilestone(510, 3, 4),
    CoinMilestone(550, 0, 2),
    CoinMilestone(590, 1, 6),
    CoinMilestone(630, 3, 5),
    CoinMilestone(670, 1, 7),
    CoinMilestone(710, 1, 8),
    CoinMilestone(750, 3, 6),
    CoinMilestone(790, 0, 3),
    CoinMilestone(830, 1, 9),
    CoinMilestone(870, 3, 7),
    CoinMilestone(910, 1, 10),
    CoinMilestone(950, 1, 11),
    CoinMilestone(990, 3, 8),
    CoinMilestone(1030, 0, 4),
    CoinMilestone(1070, 1, 12),
    CoinMilestone(1110, 3, 9),
    CoinMilestone(1150, 1, 13),
    CoinMilestone(1190, 1, 14),
    CoinMilestone(1230, 3, 10),
    CoinMilestone(1270, 0, 5),
    CoinMilestone(1310, 1, 15),
    CoinMilestone(1350, 3, 11),
    CoinMilestone(1390, 1, 16),
    CoinMilestone(1430, 1, 17),
    CoinMilestone(1470, 3, 12),
    CoinMilestone(1510, 0, 6),
    CoinMilestone(1550, 1, 18),
    CoinMilestone(1590, 4, 0),
    CoinMilestone(1630, 1, 19),
    CoinMilestone(1670, 1, 20),
    CoinMilestone(1710, 4, 1),
    CoinMilestone(1750, 0, 7),
    CoinMilestone(1790, 1, 21),
    CoinMilestone(1830, 4, 2),
    CoinMilestone(1870, 1, 22),
    CoinMilestone(1910, 1, 23),
    CoinMilestone(1950, 4, 3),
    CoinMilestone(1990, 0, 8),
    CoinMilestone(2030, 1, 24),
    CoinMilestone(2070, 4, 4),
    CoinMilestone(2110, 1, 25),
    CoinMilestone(2150, 1, 26),
    CoinMilestone(2190, 4, 5),
    CoinMilestone(2230, 0, 9),
    CoinMilestone(2270, 1, 27),
    CoinMilestone(2310, 4, 6),
    CoinMilestone(2350, 1, 28),
    CoinMilestone(2390, 1, 29),
    CoinMilestone(2430, 4, 7),
    CoinMilestone(2470, 1, 30),
    CoinMilestone(2510, 1, 31),
    CoinMilestone(2550, 4, 8),
    CoinMilestone(2590, 1, 32),
    CoinMilestone(2630, 1, 33),
    CoinMilestone(2670, 4, 9),
    CoinMilestone(2710, 1, 34),
    CoinMilestone(2750, 1, 35),
    CoinMilestone(2790, 4, 10),
    CoinMilestone(2830, 1, 36),
    CoinMilestone(2870, 1, 37),
    CoinMilestone(2910, 4, 11),
    CoinMilestone(2950, 1, 38),
    CoinMilestone(2990, 1, 39),
    CoinMilestone(3030, 4, 12),
    CoinMilestone(3070, 1, 40),
    CoinMilestone(3110, 1, 41),
    CoinMilestone(3150, 1, 42),
    CoinMilestone(3190, 1, 43),
    CoinMilestone(3230, 1, 44),
    CoinMilestone(3270, 1, 45),
    CoinMilestone(3310, 1, 46),
    CoinMilestone(3350, 1, 47),
    CoinMilestone(3390, 1, 48),
    CoinMilestone(3430, 1, 49),
    CoinMilestone(3470, 1, 50),
    CoinMilestone(3510, 1, 51),
    CoinMilestone(3550, 1, 52),
    CoinMilestone(3590, 1, 53),
    CoinMilestone(3630, 1, 54),
    CoinMilestone(3670, 1, 55),
    CoinMilestone(4000, 2, 0),
};
int g_coinMilestoneRewards[57];

} /* extern "C" */
