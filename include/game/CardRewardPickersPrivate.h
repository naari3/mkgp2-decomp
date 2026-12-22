#ifndef GAME_CARD_REWARD_PICKERS_PRIVATE_H
#define GAME_CARD_REWARD_PICKERS_PRIVATE_H

/*
 * game/CardReward.cpp (0x80209330..0x80209FA4): the card reward item
 * pickers, which pick an item the player does not own yet in a shuffled
 * order, and the reward tables they read.
 */

#include "game/types/PlayerData.h"

struct RewardItemList {
    const int *items;
    int count;
};

extern "C" {
extern int g_roundIndex;
extern RewardItemList g_rewardItemLists[2];
unsigned char PlayerData_HasItem(PlayerData *pd, int item, int mode);
void PlayerData_Reset(PlayerData *pd, int a);
unsigned char PlayerData_LoadFromCard(PlayerData *pd, void *src, int a);
unsigned char IsCardValid(void);
int Rand15(void);
int WrapInRange(int v, int lo, int hi);

extern int g_cardRewardItem;

int CardReward_GetItem(void);
int CardSnapshot_ResolveCommonItems(void **cards);
extern PlayerData g_playerData;
extern int g_cardRewardPicked;
extern int g_cardRewardCategoryItems[65];
int CardReward_PickForCategory(int);
extern int g_ccClass;
extern int g_cardRewardCommonItems;
extern int g_cardRewardRandomItem;
unsigned char PlayerData_HasReachedRound(PlayerData *pd, int cc, int course, int stage);
void card_pack(PlayerData *pd, void *buf, int mode);
int CardReward_Pick(int course, int stage);
void CardReward_RollRandomItem(void);
}

static inline bool CardOK() {
    if (IsCardValid()) {
        return true;
    }
    return false;
}

/* Fills out[0..n) with tbl[0..n) in a random order. */
static inline void Shuffle(int *out, const int *tbl, int n) {
    bool *used = new bool[n];
    for (int i = 0; i < n; i++) {
        out[i] = -1;
        used[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        int r = Rand15() % n;
        while (used[r] == 1) {
            r = WrapInRange(r + 1, 0, n - 1);
        }
        used[r] = 1;
        out[i] = tbl[r];
    }
    delete[] used;
}


#endif
