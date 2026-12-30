/*
 * imamura/CoinMilage.cpp (by its own debug string): the coin
 * bonus getters and the coin milestone unlock check (each milestone is a
 * mileage threshold that can unlock an item for the current character), the
 * post-race coin reward calculation, the coin ticket / milestone table lookups
 * and their static initializer.
 *
 * One unit: the static initializer ends it, and the debug string of
 * CheckCoinMilestones comes after the reward tables in .rodata.
 */

#include "game/CoinMilage.h"
#include "game/GameIds.h"
#include "game/clGame.h"
#include "game/CoinMilestone.h"
#include "game/FlowScene.h"
#include "game/PlayerData.h"
#include "game/types/RoundResult.h"
#include "game/unused_zero.h"
#include "game/speed_curves.h"
#include "game/CardReward.h"
#include "game/Debug.h"
#include "game/RaceClock.h"
#include "game/types/RankSlot.h"
#include "game/RoundResult.h"
#include "game/KeepWithin.h"

/* One course's recorded time attack (TaRecord in clGameTimeAttack.cpp). Only
 * time is read here, and only from fwd and rev. */
struct CoinTimeEntry {
        int character;
    const char *file;
    int frames;
    float time;
};

/* The reward tables and the time trial records (the constant pool of
 * CalcEarnedCoins), defined first: the debug string of CheckCoinMilestones
 * comes after them in .rodata. */
extern "C" {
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
static const int kTaExtraBonus[3] = {
    10, 10, 10,
};

/* By cup, short and long. */
static const float kParTime[8][2] = {
    { 114.0f, 116.0f }, /* CUP_MR */
    { 126.0f, 117.0f }, /* CUP_DK */
    { 117.0f, 142.0f }, /* CUP_WC */
    { 125.0f, 150.0f }, /* CUP_PC */
    { 130.0f, 157.0f }, /* CUP_KP */
    { 137.0f, 144.0f }, /* CUP_RB */
    { 135.0f, 132.0f }, /* CUP_YI */
    { 144.0f, 142.0f } /* CUP_DN */
};
extern const int g_coinMilestoneCharas[CHARA_COUNT] = {
    CHARA_MARIO, CHARA_PEACH, CHARA_DK, CHARA_MSPACMAN, CHARA_WALUIGI, CHARA_YOSHI, CHARA_BOWSER,
    CHARA_MAMETCH, CHARA_PACMAN, CHARA_BLINKY, CHARA_WARIO, CHARA_TOAD, CHARA_LUIGI
};
extern const int g_coinMilestoneTickets[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
extern const int g_coinTicketAnimIds[10] = {
    RES_CP_WIG_PROFESSOR,
    RES_CP_WIG_COWBOY,
    RES_CP_WIG_COLOURFUL,
    RES_CP_WIG_CLEOPATRA,
    RES_CP_WIG_PIRATE,
    RES_CP_WIG_SAMURAI,
    RES_CP_WIG_BEAR,
    RES_CP_WIG_CAT,
    RES_CP_WIG_HATTER,
    RES_CP_WIG_DINOSAUR
};
/* Ticket label per kind, [i][isEnglishVersion()]. */
const char *g_coinTicketTexts[10][2] = {
    { "ちょんまげ", "Special" },
    { "ウォンテッド", "Special" },
    { "アフロ", "Special" },
    { "げいしゃ", "Special" },
    { "かいぞく", "Special" },
    { "かぶと", "Special" },
    { "くまちゃん", "Special" },
    { "ネコミミ", "Special" },
    { "マジシャン", "Special" },
    { "きょうりゅう", "Special" },
};

/* The bonuses of the last race; -1 = not awarded. */
int g_coinGoalBonus = -1;
int g_positionBonus = -1;
int g_challengeCoins = -1;
int g_taTimeBonus = -1;
int g_taExtraBonus = -1;
int g_coinMilestoneRewardPos;
int g_earnedCoins;
int g_baseCoins;
int g_coinMilageBeforeRace;

extern int g_coinMilestoneRewards[57];

/* How far the race time is over the par time (`over`, in seconds): 0 under
 * par, 1 within 5 seconds, 2 within 10, 3 more. */
static int TimeRank(float over) {
    if (over < 0.0f) {
        return 0;
    }
    if (over < 5.0f) {
        return 1;
    }
    if (over < 10.0f) {
        return 2;
    }
    return 3;
}

static int CourseClearIndex(int course, int reverse, int isLong) { return isLong + course * 4 + reverse * 2; }
} /* extern "C" */

/* The coin ticket and milestone tables and their lookups. */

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

/* The first of the 93 milestones above mileage, -1 past the last. */
int CoinMilestone_FindIndex(int mileage) {
    for (int i = 0; i < 93; i++) {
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

/* The coins this race earns: coins picked up, a bonus for reaching the coin
 * goal, a placing bonus (GP, versus; places past 3rd get the last column),
 * and in time attack a time bonus against the course's par time (100cc,
 * 150cc) and, at 150cc on a course already cleared, a bonus for 1st.
 * A bonus that does not apply stays -1. Declared int but returns nothing. */
int CalcEarnedCoins(void) {
    g_earnedCoins = 0;
    g_baseCoins = 0;
    g_coinGoalBonus = 0;
    g_positionBonus = -1;
    g_challengeCoins = -1;
    g_taTimeBonus = -1;
    g_taExtraBonus = -1;
    g_coinMilageBeforeRace = GetCoinMilage(&g_playerData);
    int cc = g_ccClass;
    g_baseCoins = RoundResult_GetInstance()->coins;
    g_coinGoalBonus = 0;
    clRsInfomation *r = RoundResult_GetInstance();
    if (r->coins >= r->coinGoal) {
        g_coinGoalBonus = kCoinGoalBonus[cc];
    }
    int rank = 3;
    for (int i = 0; i < 3; i++) {
        if (RankSlot_GetByIndex(i)->localPlayer == 1) {
            rank = i;
        }
    }
    if (g_gameMode == GAMEMODE_GP) {
        int c = cc;
        if (cc == CCCLASS_150 && g_cc150RaceCount > 0) {
            c = 3;
        }
        g_positionBonus = kPositionGP[c][rank];
    } else if (g_gameMode == GAMEMODE_VS) {
        g_positionBonus = kPositionVS[cc][rank];
    }
    if (g_gameMode == GAMEMODE_TA && cc == CCCLASS_100) {
        int k = TimeRank(g_totalRaceTime - kParTime[g_cupId - 1][g_longRoundFlag]);
        if (!g_raceEnded) {
            k = 3;
        }
        g_taTimeBonus = kTaTimeBonus100cc[k];
    }
    if (g_gameMode == GAMEMODE_TA && cc == CCCLASS_150) {
        CoinTimeEntry fwd100[8][2] = {
            { { 0, "ta_mr_short.bin", 7128, 117.0f }, { 1, "ta_mr_long.bin", 7192, 118.0f } },
            { { 6, "ta_dk_short.bin", 6653, 111.0f }, { 6, "ta_dk_long.bin", 6976, 120.0f } },
            { { 2, "ta_wc_short.bin", 7052, 119.0f }, { 2, "ta_wc_long.bin", 8605, 144.0f } },
            { { 8, "ta_pc_short.bin", 7793, 127.0f }, { 8, "ta_pc_long.bin", 8983, 150.0f } },
            { { 4, "ta_kp_short.bin", 7730, 130.0f }, { 4, "ta_kp_long.bin", 7086, 119.0f } },
            { { 3, "ta_rb_short.bin", 8575, 140.0f }, { 10, "ta_rb_long.bin", 8784, 147.0f } },
            { { 3, "ta_yi_short.bin", 8575, 140.0f }, { 10, "ta_rb_long.bin", 8784, 147.0f } },
            { { 3, "ta_rb_short.bin", 8575, 140.0f }, { 10, "ta_rb_long.bin", 8784, 147.0f } },
        };
        CoinTimeEntry fwd[8][2] = {
            { { 0, "ta_mr_short.bin", 7443, 122.1f }, { 1, "ta_mr_long.bin", 7714, 126.5f } },
            { { 10, "ta_dk_short.bin", 6472, 105.9f }, { 8, "ta_dk_long.bin", 7686, 126.1f } },
            { { 2, "ta_wc_short.bin", 7847, 128.7f }, { 12, "ta_wc_long.bin", 7876, 129.2f } },
            { { 8, "ta_pc_short.bin", 7373, 120.8f }, { 9, "ta_pc_long.bin", 8542, 140.3f } },
            { { 7, "ta_kp_short.bin", 7400, 121.3f }, { 3, "ta_kp_long.bin", 8932, 146.8f } },
            { { 11, "ta_rb_short.bin", 9052, 148.8f }, { 5, "ta_rb_long.bin", 9548, 154.1f } },
            { { 4, "ta_yi_short.bin", 7528, 123.4f }, { 2, "ta_yi_long.bin", 8170, 132.0f } },
            { { 0, "ta_dn_short.bin", 7746, 127.1f }, { 4, "ta_dn_long.bin", 7580, 125.3f } },
        };
        CoinTimeEntry rev100[8][2] = {
            { { 0, "ta_mr_shortR.bin", 7146, 117.5f }, { 1, "ta_mr_longR.bin", 7316, 118.5f } },
            { { 6, "ta_dk_shortR.bin", 6748, 112.0f }, { 6, "ta_dk_longR.bin", 7067, 119.5f } },
            { { 2, "ta_wc_shortR.bin", 7143, 118.5f }, { 2, "ta_wc_longR.bin", 8652, 142.0f } },
            { { 8, "ta_pc_shortR.bin", 7727, 127.0f }, { 8, "ta_pc_longR.bin", 9021, 152.0f } },
            { { 4, "ta_kp_shortR.bin", 7880, 130.5f }, { 4, "ta_kp_longR.bin", 7216, 118.5f } },
            { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
            { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
            { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
        };
        CoinTimeEntry rev[8][2] = {
            { { 6, "ta_mr_shortR.bin", 7503, 123.1f }, { 1, "ta_mr_longR.bin", 7627, 125.1f } },
            { { 7, "ta_dk_shortR.bin", 6487, 106.1f }, { 12, "ta_dk_longR.bin", 7626, 125.1f } },
            { { 6, "ta_wc_shortR.bin", 7929, 130.1f }, { 5, "ta_wc_longR.bin", 7818, 131.3f } },
            { { 3, "ta_pc_shortR.bin", 7526, 123.4f }, { 10, "ta_pc_longR.bin", 8630, 141.8f } },
            { { 10, "ta_kp_shortR.bin", 7372, 120.8f }, { 12, "ta_kp_longR.bin", 8836, 145.2f } },
            { { 9, "ta_rb_shortR.bin", 9018, 148.2f }, { 7, "ta_rb_longR.bin", 9888, 162.7f } },
            { { 2, "ta_yi_shortR.bin", 7558, 123.9f }, { 4, "ta_yi_longR.bin", 8199, 134.6f } },
            { { 11, "ta_dn_shortR.bin", 7708, 126.4f }, { 0, "ta_dn_longR.bin", 7687, 126.1f } },
        };
        const CoinTimeEntry *t;
        if (g_reverseRoundFlag == 0) {
            t = &fwd[g_cupId - 1][g_longRoundFlag];
        } else {
            t = &rev[g_cupId - 1][g_longRoundFlag];
        }
        int k = TimeRank(g_totalRaceTime - t->time);
        if (!g_raceEnded) {
            k = 3;
        }
        g_taTimeBonus = kTaTimeBonus150cc[k];
        if (!RoundResult_GetInstance()->firstClear) {
            if (g_playerData.completed[1][0][CourseClearIndex(g_cupId - 1, g_reverseRoundFlag, g_longRoundFlag)] == 1) {
                g_taExtraBonus = RankSlot_GetByIndex(0)->localPlayer ? kTaExtraBonus[cc] : 0;
            }
        }
    }
    g_earnedCoins = g_baseCoins + g_coinGoalBonus;
    if (g_positionBonus >= 0) {
        g_earnedCoins += g_positionBonus;
    }
    if (g_taTimeBonus >= 0) {
        g_earnedCoins += g_taTimeBonus;
    }
    if (g_taExtraBonus >= 0) {
        g_earnedCoins += g_taExtraBonus;
    }
}

/* Adds the challenge coins (none if negative) to the earned coins. */
void AddChallengeCoins(void) {
    KeepAtLeast(g_challengeCoins, 0);
    int total = g_earnedCoins;
    total += g_challengeCoins;
    g_earnedCoins = total;
}

void CheckEarnedCoinMilestones(PlayerData *playerData) { CheckCoinMilestones(playerData, g_earnedCoins); }

/* Walks the coin mileage from the card's value up to value + add and, for
 * each item milestone passed, gives the card an item for the character.
 * The items given are listed in g_coinMilestoneRewards, ended by -1. */
void CheckCoinMilestones(PlayerData *playerData, int add) {
    for (int i = 0; i < 57; i++) {
        g_coinMilestoneRewards[i] = -1;
    }
    g_coinMilestoneRewardPos = 0;
    int count = 0;
    int end = add + GetCoinMilage(playerData);
    int index = CoinMilestone_FindIndex(GetCoinMilage(playerData));
    CoinMilestone *m = CoinMilestone_Get(index);
    if (m == 0) {
        return;
    }
    for (int mileage = GetCoinMilage(playerData); mileage <= end; mileage++) {
        if (mileage >= m->threshold) {
            if (m->type == MILESTONE_ITEM) {
                CardReward_PickForCharacter(g_characterId);
                int id = CardReward_GetPicked();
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

int GetBaseCoins(void) { return g_baseCoins; }

int GetCoinGoalBonus(void) { return g_coinGoalBonus; }

int GetPositionBonus(void) { return g_positionBonus; }

int GetChallengeCoins(void) { return g_challengeCoins; }

int GetTaTimeBonus(void) { return g_taTimeBonus; }

int GetTaExtraBonus(void) { return g_taExtraBonus; }

int GetCoinMilageBeforeRace(void) { return g_coinMilageBeforeRace; }
void SetChallengeCoins(int coins) { g_challengeCoins = coins; }

/* The milestone table (param = index within the type). Its
 * entries are constructed, so the compiler fills it from the unit's static
 * initializer. */
CoinMilestone g_coinMilestones[93] = {
    CoinMilestone(30, MILESTONE_ORIGINAL_KART, 0),
    CoinMilestone(70, MILESTONE_TICKET, 0),
    CoinMilestone(110, MILESTONE_ITEM, 0),
    CoinMilestone(150, MILESTONE_ORIGINAL_KART, 1),
    CoinMilestone(190, MILESTONE_ITEM, 1),
    CoinMilestone(230, MILESTONE_ITEM, 2),
    CoinMilestone(270, MILESTONE_ORIGINAL_KART, 2),
    CoinMilestone(310, MILESTONE_TICKET, 1),
    CoinMilestone(350, MILESTONE_ITEM, 3),
    CoinMilestone(390, MILESTONE_ORIGINAL_KART, 3),
    CoinMilestone(430, MILESTONE_ITEM, 4),
    CoinMilestone(470, MILESTONE_ITEM, 5),
    CoinMilestone(510, MILESTONE_ORIGINAL_KART, 4),
    CoinMilestone(550, MILESTONE_TICKET, 2),
    CoinMilestone(590, MILESTONE_ITEM, 6),
    CoinMilestone(630, MILESTONE_ORIGINAL_KART, 5),
    CoinMilestone(670, MILESTONE_ITEM, 7),
    CoinMilestone(710, MILESTONE_ITEM, 8),
    CoinMilestone(750, MILESTONE_ORIGINAL_KART, 6),
    CoinMilestone(790, MILESTONE_TICKET, 3),
    CoinMilestone(830, MILESTONE_ITEM, 9),
    CoinMilestone(870, MILESTONE_ORIGINAL_KART, 7),
    CoinMilestone(910, MILESTONE_ITEM, 10),
    CoinMilestone(950, MILESTONE_ITEM, 11),
    CoinMilestone(990, MILESTONE_ORIGINAL_KART, 8),
    CoinMilestone(1030, MILESTONE_TICKET, 4),
    CoinMilestone(1070, MILESTONE_ITEM, 12),
    CoinMilestone(1110, MILESTONE_ORIGINAL_KART, 9),
    CoinMilestone(1150, MILESTONE_ITEM, 13),
    CoinMilestone(1190, MILESTONE_ITEM, 14),
    CoinMilestone(1230, MILESTONE_ORIGINAL_KART, 10),
    CoinMilestone(1270, MILESTONE_TICKET, 5),
    CoinMilestone(1310, MILESTONE_ITEM, 15),
    CoinMilestone(1350, MILESTONE_ORIGINAL_KART, 11),
    CoinMilestone(1390, MILESTONE_ITEM, 16),
    CoinMilestone(1430, MILESTONE_ITEM, 17),
    CoinMilestone(1470, MILESTONE_ORIGINAL_KART, 12),
    CoinMilestone(1510, MILESTONE_TICKET, 6),
    CoinMilestone(1550, MILESTONE_ITEM, 18),
    CoinMilestone(1590, MILESTONE_KART_TUNE, 0),
    CoinMilestone(1630, MILESTONE_ITEM, 19),
    CoinMilestone(1670, MILESTONE_ITEM, 20),
    CoinMilestone(1710, MILESTONE_KART_TUNE, 1),
    CoinMilestone(1750, MILESTONE_TICKET, 7),
    CoinMilestone(1790, MILESTONE_ITEM, 21),
    CoinMilestone(1830, MILESTONE_KART_TUNE, 2),
    CoinMilestone(1870, MILESTONE_ITEM, 22),
    CoinMilestone(1910, MILESTONE_ITEM, 23),
    CoinMilestone(1950, MILESTONE_KART_TUNE, 3),
    CoinMilestone(1990, MILESTONE_TICKET, 8),
    CoinMilestone(2030, MILESTONE_ITEM, 24),
    CoinMilestone(2070, MILESTONE_KART_TUNE, 4),
    CoinMilestone(2110, MILESTONE_ITEM, 25),
    CoinMilestone(2150, MILESTONE_ITEM, 26),
    CoinMilestone(2190, MILESTONE_KART_TUNE, 5),
    CoinMilestone(2230, MILESTONE_TICKET, 9),
    CoinMilestone(2270, MILESTONE_ITEM, 27),
    CoinMilestone(2310, MILESTONE_KART_TUNE, 6),
    CoinMilestone(2350, MILESTONE_ITEM, 28),
    CoinMilestone(2390, MILESTONE_ITEM, 29),
    CoinMilestone(2430, MILESTONE_KART_TUNE, 7),
    CoinMilestone(2470, MILESTONE_ITEM, 30),
    CoinMilestone(2510, MILESTONE_ITEM, 31),
    CoinMilestone(2550, MILESTONE_KART_TUNE, 8),
    CoinMilestone(2590, MILESTONE_ITEM, 32),
    CoinMilestone(2630, MILESTONE_ITEM, 33),
    CoinMilestone(2670, MILESTONE_KART_TUNE, 9),
    CoinMilestone(2710, MILESTONE_ITEM, 34),
    CoinMilestone(2750, MILESTONE_ITEM, 35),
    CoinMilestone(2790, MILESTONE_KART_TUNE, 10),
    CoinMilestone(2830, MILESTONE_ITEM, 36),
    CoinMilestone(2870, MILESTONE_ITEM, 37),
    CoinMilestone(2910, MILESTONE_KART_TUNE, 11),
    CoinMilestone(2950, MILESTONE_ITEM, 38),
    CoinMilestone(2990, MILESTONE_ITEM, 39),
    CoinMilestone(3030, MILESTONE_KART_TUNE, 12),
    CoinMilestone(3070, MILESTONE_ITEM, 40),
    CoinMilestone(3110, MILESTONE_ITEM, 41),
    CoinMilestone(3150, MILESTONE_ITEM, 42),
    CoinMilestone(3190, MILESTONE_ITEM, 43),
    CoinMilestone(3230, MILESTONE_ITEM, 44),
    CoinMilestone(3270, MILESTONE_ITEM, 45),
    CoinMilestone(3310, MILESTONE_ITEM, 46),
    CoinMilestone(3350, MILESTONE_ITEM, 47),
    CoinMilestone(3390, MILESTONE_ITEM, 48),
    CoinMilestone(3430, MILESTONE_ITEM, 49),
    CoinMilestone(3470, MILESTONE_ITEM, 50),
    CoinMilestone(3510, MILESTONE_ITEM, 51),
    CoinMilestone(3550, MILESTONE_ITEM, 52),
    CoinMilestone(3590, MILESTONE_ITEM, 53),
    CoinMilestone(3630, MILESTONE_ITEM, 54),
    CoinMilestone(3670, MILESTONE_ITEM, 55),
    CoinMilestone(COINS_VIEW_UNLOCK, MILESTONE_VIEW_UNLOCK, 0),
};
int g_coinMilestoneRewards[57];
