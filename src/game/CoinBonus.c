/*
 * 0x802161C4..0x80216540: coin bonus getters and the coin milestone
 * unlock check (each milestone is a mileage threshold that can unlock
 * an item for the current character).
 */

#include "game/CoinMilestone.h"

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
extern const char lbl_803C4B4C[];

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
                    DebugPrintf(lbl_803C4B4C, mileage, 323);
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
