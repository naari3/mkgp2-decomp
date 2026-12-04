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
#include "game/CoinMilestone.h"
#include "game/FadeLogo.h"
#include "game/types/CoinTimeTable.h"

/* The reward tables and the time trial records (the constant pool of
 * CalcEarnedCoins), defined first: the debug string of CheckCoinMilestones
 * comes after them in .rodata. */
extern "C" {
extern const char lbl_803C452C[16];
extern const char lbl_803C453C[15];
extern const char lbl_803C454C[16];
extern const char lbl_803C455C[15];
extern const char lbl_803C456C[16];
extern const char lbl_803C457C[15];
extern const char lbl_803C458C[16];
extern const char lbl_803C459C[15];
extern const char lbl_803C45AC[16];
extern const char lbl_803C45BC[15];
extern const char lbl_803C45CC[16];
extern const char lbl_803C45DC[15];
extern const char lbl_803C45EC[16];
extern const char lbl_803C46FC[15];
extern const char lbl_803C470C[16];
extern const char lbl_803C471C[16];
extern const char lbl_803C482C[17];
extern const char lbl_803C4840[16];
extern const char lbl_803C4850[17];
extern const char lbl_803C4864[16];
extern const char lbl_803C4874[17];
extern const char lbl_803C4888[16];
extern const char lbl_803C4898[17];
extern const char lbl_803C48AC[16];
extern const char lbl_803C48BC[17];
extern const char lbl_803C48D0[16];
extern const char lbl_803C48E0[17];
extern const char lbl_803C48F4[16];
extern const char lbl_803C4A04[17];
extern const char lbl_803C4A18[16];
extern const char lbl_803C4A28[17];
extern const char lbl_803C4A3C[16];

/* Display colour and coin milestone scale pairs preceding the reward tables. */
extern const float CalcEarnedCoins_rodata_803C3F50[258] = {
    0.0f, 0.0f, 0.0f, 1.0f, 0.699999988079071f, 0.8999999761581421f, 0.0f, 0.0f,
    500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f,
    4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
    1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f,
    5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f,
    2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f,
    0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f,
    3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f,
    500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f,
    4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
    1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f,
    5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f,
    2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f,
    0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f,
    3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f,
    500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f,
    4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f,
    1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f,
    5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f,
    2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f,
    0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f,
    3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f,
    500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f,
    4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
    1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f,
    5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f,
    2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f,
    0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f,
    3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f,
    500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f,
    4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f,
    1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f,
    5000.0f, 83.33333587646484f,
};
static const int kWinBonus[3] = {
    5, 5, 5,
};
static const int kPositionGP[4][4] = {
    10, 8, 6, 5, 10, 8, 6, 5,
    10, 8, 6, 5, 10, 8, 6, 5,
};
static const int kPositionVS[3][4] = {
    20, 15, 12, 10, 20, 15, 12, 10,
    20, 15, 12, 10,
};
static const int kTimeBonusA[4] = {
    20, 15, 12, 10,
};
static const int kTimeBonusB[4] = {
    25, 20, 15, 10,
};
static const int kPerfectBonus[3] = {
    10, 10, 10,
};
static const float kParTime[8][2] = {
    114.0f, 116.0f, 126.0f, 117.0f, 117.0f, 142.0f, 125.0f, 150.0f,
    130.0f, 157.0f, 137.0f, 144.0f, 135.0f, 132.0f, 144.0f, 142.0f,
};
extern const int g_coinMilestoneCharas[13] = { 0, 3, 6, 9, 11, 7, 4, 12, 8, 10, 2, 5, 1 };
extern const int g_coinMilestoneTickets[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
extern const int g_coinTicketAnimIds[10] = { 3140, 3136, 3135, 3137, 3138, 3141, 3143, 3139, 3144, 3142 };
extern const int lbl_803C44C4[3] = { TEXT_WORD(0x82, 0xBF, 0x82, 0xE5), TEXT_WORD(0x82, 0xF1, 0x82, 0xDC), TEXT_WORD(0x82, 0xB0, 0, 0) };
extern const int lbl_803C44D0[4] = { TEXT_WORD(0x83, 'E', 0x83, 'H'), TEXT_WORD(0x83, 0x93, 0x83, 'e'), TEXT_WORD(0x83, 'b', 0x83, 'h'), 0 };
extern const int lbl_803C44E0[3] = { TEXT_WORD(0x82, 0xB0, 0x82, 0xA2), TEXT_WORD(0x82, 0xB5, 0x82, 0xE1), 0 };
extern const int lbl_803C44EC[3] = { TEXT_WORD(0x82, 0xA9, 0x82, 0xA2), TEXT_WORD(0x82, 0xBC, 0x82, 0xAD), 0 };
extern const int lbl_803C44F8[3] = { TEXT_WORD(0x82, 0xAD, 0x82, 0xDC), TEXT_WORD(0x82, 0xBF, 0x82, 0xE1), TEXT_WORD(0x82, 0xF1, 0, 0) };
extern const int lbl_803C4504[3] = { TEXT_WORD(0x83, 'l', 0x83, 'R'), TEXT_WORD(0x83, '~', 0x83, '~'), 0 };
extern const int lbl_803C4510[3] = { TEXT_WORD(0x83, '}', 0x83, 'W'), TEXT_WORD(0x83, 'V', 0x83, 0x83), TEXT_WORD(0x83, 0x93, 0, 0) };
extern const int lbl_803C451C[4] = { TEXT_WORD(0x82, 0xAB, 0x82, 0xE5), TEXT_WORD(0x82, 0xA4, 0x82, 0xE8), TEXT_WORD(0x82, 0xE3, 0x82, 0xA4), 0 };
extern const char lbl_803C452C[16] = "ta_mr_short.bin";
extern const char lbl_803C453C[15] = "ta_mr_long.bin";
extern const char lbl_803C454C[16] = "ta_dk_short.bin";
extern const char lbl_803C455C[15] = "ta_dk_long.bin";
extern const char lbl_803C456C[16] = "ta_wc_short.bin";
extern const char lbl_803C457C[15] = "ta_wc_long.bin";
extern const char lbl_803C458C[16] = "ta_pc_short.bin";
extern const char lbl_803C459C[15] = "ta_pc_long.bin";
extern const char lbl_803C45AC[16] = "ta_kp_short.bin";
extern const char lbl_803C45BC[15] = "ta_kp_long.bin";
extern const char lbl_803C45CC[16] = "ta_rb_short.bin";
extern const char lbl_803C45DC[15] = "ta_rb_long.bin";
extern const char lbl_803C45EC[16] = "ta_yi_short.bin";
static const CoinTimeTable kTimesFwdShort = {{
    { { 0, lbl_803C452C, 7128, 117.0f }, { 1, lbl_803C453C, 7192, 118.0f } },
    { { 6, lbl_803C454C, 6653, 111.0f }, { 6, lbl_803C455C, 6976, 120.0f } },
    { { 2, lbl_803C456C, 7052, 119.0f }, { 2, lbl_803C457C, 8605, 144.0f } },
    { { 8, lbl_803C458C, 7793, 127.0f }, { 8, lbl_803C459C, 8983, 150.0f } },
    { { 4, lbl_803C45AC, 7730, 130.0f }, { 4, lbl_803C45BC, 7086, 119.0f } },
    { { 3, lbl_803C45CC, 8575, 140.0f }, { 10, lbl_803C45DC, 8784, 147.0f } },
    { { 3, lbl_803C45EC, 8575, 140.0f }, { 10, lbl_803C45DC, 8784, 147.0f } },
    { { 3, lbl_803C45CC, 8575, 140.0f }, { 10, lbl_803C45DC, 8784, 147.0f } },
}};
extern const char lbl_803C46FC[15] = "ta_yi_long.bin";
extern const char lbl_803C470C[16] = "ta_dn_short.bin";
extern const char lbl_803C471C[16] = "ta_dn_long.bin";
static const CoinTimeTable kTimesFwd = {{
    { { 0, lbl_803C452C, 7443, 122.0999984741211f }, { 1, lbl_803C453C, 7714, 126.5f } },
    { { 10, lbl_803C454C, 6472, 105.9000015258789f }, { 8, lbl_803C455C, 7686, 126.0999984741211f } },
    { { 2, lbl_803C456C, 7847, 128.6999969482422f }, { 12, lbl_803C457C, 7876, 129.1999969482422f } },
    { { 8, lbl_803C458C, 7373, 120.80000305175781f }, { 9, lbl_803C459C, 8542, 140.3000030517578f } },
    { { 7, lbl_803C45AC, 7400, 121.30000305175781f }, { 3, lbl_803C45BC, 8932, 146.8000030517578f } },
    { { 11, lbl_803C45CC, 9052, 148.8000030517578f }, { 5, lbl_803C45DC, 9548, 154.10000610351562f } },
    { { 4, lbl_803C45EC, 7528, 123.4000015258789f }, { 2, lbl_803C46FC, 8170, 132.0f } },
    { { 0, lbl_803C470C, 7746, 127.0999984741211f }, { 4, lbl_803C471C, 7580, 125.30000305175781f } },
}};
extern const char lbl_803C482C[17] = "ta_mr_shortR.bin";
extern const char lbl_803C4840[16] = "ta_mr_longR.bin";
extern const char lbl_803C4850[17] = "ta_dk_shortR.bin";
extern const char lbl_803C4864[16] = "ta_dk_longR.bin";
extern const char lbl_803C4874[17] = "ta_wc_shortR.bin";
extern const char lbl_803C4888[16] = "ta_wc_longR.bin";
extern const char lbl_803C4898[17] = "ta_pc_shortR.bin";
extern const char lbl_803C48AC[16] = "ta_pc_longR.bin";
extern const char lbl_803C48BC[17] = "ta_kp_shortR.bin";
extern const char lbl_803C48D0[16] = "ta_kp_longR.bin";
extern const char lbl_803C48E0[17] = "ta_rb_shortR.bin";
extern const char lbl_803C48F4[16] = "ta_rb_longR.bin";
static const CoinTimeTable kTimesRevShort = {{
    { { 0, lbl_803C482C, 7146, 117.5f }, { 1, lbl_803C4840, 7316, 118.5f } },
    { { 6, lbl_803C4850, 6748, 112.0f }, { 6, lbl_803C4864, 7067, 119.5f } },
    { { 2, lbl_803C4874, 7143, 118.5f }, { 2, lbl_803C4888, 8652, 142.0f } },
    { { 8, lbl_803C4898, 7727, 127.0f }, { 8, lbl_803C48AC, 9021, 152.0f } },
    { { 4, lbl_803C48BC, 7880, 130.5f }, { 4, lbl_803C48D0, 7216, 118.5f } },
    { { 7, lbl_803C48E0, 8577, 138.5f }, { 5, lbl_803C48F4, 8829, 146.5f } },
    { { 7, lbl_803C48E0, 8577, 138.5f }, { 5, lbl_803C48F4, 8829, 146.5f } },
    { { 7, lbl_803C48E0, 8577, 138.5f }, { 5, lbl_803C48F4, 8829, 146.5f } },
}};
extern const char lbl_803C4A04[17] = "ta_yi_shortR.bin";
extern const char lbl_803C4A18[16] = "ta_yi_longR.bin";
extern const char lbl_803C4A28[17] = "ta_dn_shortR.bin";
extern const char lbl_803C4A3C[16] = "ta_dn_longR.bin";
static const CoinTimeTable kTimesRev = {{
    { { 6, lbl_803C482C, 7503, 123.0999984741211f }, { 1, lbl_803C4840, 7627, 125.0999984741211f } },
    { { 7, lbl_803C4850, 6487, 106.0999984741211f }, { 12, lbl_803C4864, 7626, 125.0999984741211f } },
    { { 6, lbl_803C4874, 7929, 130.10000610351562f }, { 5, lbl_803C4888, 7818, 131.3000030517578f } },
    { { 3, lbl_803C4898, 7526, 123.4000015258789f }, { 10, lbl_803C48AC, 8630, 141.8000030517578f } },
    { { 10, lbl_803C48BC, 7372, 120.80000305175781f }, { 12, lbl_803C48D0, 8836, 145.1999969482422f } },
    { { 9, lbl_803C48E0, 9018, 148.1999969482422f }, { 7, lbl_803C48F4, 9888, 162.6999969482422f } },
    { { 2, lbl_803C4A04, 7558, 123.9000015258789f }, { 4, lbl_803C4A18, 8199, 134.60000610351562f } },
    { { 11, lbl_803C4A28, 7708, 126.4000015258789f }, { 0, lbl_803C4A3C, 7687, 126.0999984741211f } },
}};
} /* extern "C" */

extern "C" {

extern int g_extraCoinsToAdd;
extern int g_coinMilageBeforeRace;
extern int extraBattleBonus;
extern int battleBonus;
extern int positionBonus;
extern int winBonus;
extern int baseCoins;
extern int g_earnedCoins;
extern int g_characterId;

extern int g_coinMilestoneRewards[57];
extern int g_coinMilestoneRewardPos;

int GetCoinMilage(void *playerData);
void CardReward_PickForCategory(int character);
int CardReward_GetPicked(void);
void PlayerData_GrantItem(void *playerData, int id, int on);
void DebugPrintf(const char *fmt, ...);

void SetCoinCount(int n) {
    g_extraCoinsToAdd = n;
}

int GetCoinMilageBeforeRace(void) {
    return g_coinMilageBeforeRace;
}

int GetExtraBattleBonus(void) {
    return extraBattleBonus;
}

int GetBattleBonus(void) {
    return battleBonus;
}

int GetCoinCount(void) {
    return g_extraCoinsToAdd;
}

int GetPositionBonus(void) {
    return positionBonus;
}

int GetWinBonus(void) {
    return winBonus;
}

int GetBaseCoins(void) {
    return baseCoins;
}

int GetEarnedCoins(void) {
    return g_earnedCoins;
}

int CoinMilestone_PopUnlocked(void) {
    if (g_coinMilestoneRewardPos >= 56) {
        return -1;
    }
    return g_coinMilestoneRewards[g_coinMilestoneRewardPos++];
}

static inline CoinMilestone *GetMilestone(int i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 93) {
        return 0;
    }
    return &g_coinMilestones[i];
}

static inline int FindMilestone(int mileage) {
    int i;
    for (i = 0; i < 93; i++) {
        if (mileage < g_coinMilestones[i].threshold) {
            return i;
        }
    }
    return -1;
}

void CheckCoinMilestones(void *playerData, int add) {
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
    index = FindMilestone(GetCoinMilage(playerData));
    m = GetMilestone(index);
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
                    PlayerData_GrantItem(playerData, id, 1);
                }
                g_coinMilestoneRewards[count++] = id;
            }
            m = GetMilestone(++index);
            if (m == 0) {
                return;
            }
        }
    }
    g_coinMilestoneRewards[count] = -1;
}

void CheckEarnedCoinMilestones(void *playerData) {
    CheckCoinMilestones(playerData, g_earnedCoins);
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

} /* extern "C" */

#include "game/types/RoundResult.h"

#include "game/types/RankSlot.h"

#include "game/types/PlayerData.h"

extern "C" {

extern const int g_coinMilestoneCharas[13];
extern const int g_coinMilestoneTickets[10];
extern const int g_coinTicketAnimIds[10];

extern PlayerData g_playerData;
extern int g_extraCoinsToAdd;
extern int g_coinMilageBeforeRace;
extern int extraBattleBonus;
extern int battleBonus;
extern int positionBonus;
extern int winBonus;
extern int baseCoins;
extern int g_earnedCoins;
extern int g_ccClass;
extern int g_gameMode;
extern int g_cupId;
extern int g_longRoundFlag;
extern int g_reverseRoundFlag;
extern unsigned char g_raceEnded;
extern float g_totalRaceTime;
extern int g_cc150RaceCount;

int GetCoinMilage(void *playerData);
RankSlot *RankSlot_GetByIndex(int i);
int isJapanese(void);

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

static inline int CourseClearIndex(int course, int reverse, int isLong) {
    return isLong + course * 4 + reverse * 2;
}

static inline unsigned char IsCourseCleared(int index) {
    return (&g_playerData.completed[1][0][0])[index];
}

int CalcEarnedCoins(void) {
    int cc;
    int rank;
    int i;
    int mode;

    g_earnedCoins = 0;
    baseCoins = 0;
    winBonus = 0;
    positionBonus = -1;
    g_extraCoinsToAdd = -1;
    battleBonus = -1;
    extraBattleBonus = -1;
    g_coinMilageBeforeRace = GetCoinMilage(&g_playerData);
    cc = g_ccClass;
    baseCoins = RoundResult_GetInstance()->coins;
    winBonus = 0;
    {
        RoundResult *r = RoundResult_GetInstance();
        if (r->coins >= r->coinGoal) {
            winBonus = kWinBonus[cc];
        }
    }
    rank = 3;
    for (i = 0; i < 3; i++) {
        if (RankSlot_GetByIndex(i)->active == 1) {
            rank = i;
        }
    }
    mode = g_gameMode;
    if (mode == 0) {
        int c = cc;
        if (cc == 2 && g_cc150RaceCount > 0) {
            c = 3;
        }
        positionBonus = kPositionGP[c][rank];
    } else if (mode == 2) {
        positionBonus = kPositionVS[cc][rank];
    }
    if (mode == 1 && cc == 1) {
        int k = TimeRank(g_totalRaceTime - kParTime[g_cupId - 1][g_longRoundFlag]);
        if (!g_raceEnded) {
            k = 3;
        }
        battleBonus = kTimeBonusA[k];
    }
    if (mode == 1 && cc == 2) {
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
        battleBonus = kTimeBonusB[k];
        if (!RoundResult_GetInstance()->firstClear) {
            if (IsCourseCleared(CourseClearIndex(g_cupId - 1, g_reverseRoundFlag, g_longRoundFlag)) == 1) {
                extraBattleBonus = RankSlot_GetByIndex(0)->active ? kPerfectBonus[cc] : 0;
            }
        }
    }
    g_earnedCoins = baseCoins + winBonus;
    if (positionBonus >= 0) {
        g_earnedCoins += positionBonus;
    }
    if (battleBonus >= 0) {
        g_earnedCoins += battleBonus;
    }
    if (extraBattleBonus >= 0) {
        g_earnedCoins += extraBattleBonus;
    }
}

} /* extern "C" */

/* The coin ticket and milestone tables and their lookups. */
/* --- owned .data 0x804EDB40..0x804EDB90 (tools/own_data.py) --- */
extern "C" char lbl_806DAE98[];
extern "C" char lbl_806DAEA0[];
extern "C" char lbl_806DAEA8[];
extern "C" const char * g_coinTicketTexts[10][2] = { (const char *)&lbl_803C44C4, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44D0, (const char *)&lbl_806DAE98, (const char *)&lbl_806DAEA0, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44E0, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44EC, (const char *)&lbl_806DAE98, (const char *)&lbl_806DAEA8, (const char *)&lbl_806DAE98, (const char *)&lbl_803C44F8, (const char *)&lbl_806DAE98, (const char *)&lbl_803C4504, (const char *)&lbl_806DAE98, (const char *)&lbl_803C4510, (const char *)&lbl_806DAE98, (const char *)&lbl_803C451C, (const char *)&lbl_806DAE98 };
extern "C" 
#include "game/types/CoinTimeTable.h"

/*
 * Coin reward tables inside the rodata pool at CalcEarnedCoins_rodata_803C3F50. The original
 * TU owned them as static const arrays (addressed off the pool base), so
 * CalcEarnedCoins does not match until that rodata is split into this TU.
 */
typedef struct CoinRodata {
    char pad000[0x408];
    int winBonus[3];
    int positionGP[4][4];
    int positionVS[3][4];
    int timeBonusA[4];
    int timeBonusB[4];
    int perfectBonus[3];
    float parTime[8][2];
    char pad530[0x7DC - 0x530];
    CoinTimeTable timesFwd;
    char pad8DC[0xAFC - 0x8DC];
    CoinTimeTable timesRev;
} CoinRodata;



#include "game/types/RankSlot.h"

#include "game/types/PlayerData.h"

extern "C" {

extern const int g_coinMilestoneCharas[13];
extern const int g_coinMilestoneTickets[10];
extern const int g_coinTicketAnimIds[10];

extern int winBonus;

int isJapanese(void);

int CoinTicket_GetAnimId(int i) {
    return g_coinTicketAnimIds[i];
}

const char *CoinTicket_GetText(int i) {
    return g_coinTicketTexts[i][isJapanese()];
}

int CoinMilestone_GetChara(int i) {
    return g_coinMilestoneCharas[i];
}

int CoinMilestone_GetTicket(int i) {
    return g_coinMilestoneTickets[i];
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

CoinMilestone *CoinMilestone_Get(int i) {
    if (i < 0) {
        return 0;
    }
    if (i >= 93) {
        return 0;
    }
    return &g_coinMilestones[i];
}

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

} /* extern "C" */
