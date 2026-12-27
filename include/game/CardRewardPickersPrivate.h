#ifndef GAME_CARD_REWARD_PICKERS_PRIVATE_H
#define GAME_CARD_REWARD_PICKERS_PRIVATE_H

/*
 * game/CardReward.cpp (0x80209330..0x80209FA4): the card reward item
 * pickers, which pick an item the player does not own yet in a shuffled
 * order, and the reward tables they read.
 */

#include "game/GameIds.h"
#include "game/types/PlayerData.h"

struct RewardItemList {
    const int *items;
    int count;
};

extern "C" {
extern int g_roundIndex;
extern RewardItemList g_rewardItemLists[2];
struct PlayerData;
unsigned char PlayerData_LoadFromCard(struct PlayerData *self, const void *raw, unsigned char publish);
#include "game/SpriteGroupCreate.h"
#include "game/PlayerData.h"
#include "game/Rand.h"
#include "game/WrapInRange.h"

extern int g_cardRewardItem;

#include "game/CardReward.h"
int CardSnapshot_ResolveCommonItems(void **cards);
extern int g_cardRewardPicked;
extern int g_cardRewardCharaItems[65];
extern enum CcClass g_ccClass;
extern int g_cardRewardCommonItems;
extern int g_cardRewardRandomItem;
/* PlayerDataCard.h declares card_pack(void *, void *, int) returning a
 * pointer; CardReward.cpp calls it with the PlayerData first, so this unit
 * keeps its own declarations of that unit's functions. */
unsigned char PlayerData_HasReachedRound(struct PlayerData *pd, int cc, int cup, int round);
void card_pack(PlayerData *pd, void *buf, int mode);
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
