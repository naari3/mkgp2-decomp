#ifndef GAME_CARD_REWARD_PICKERS_PRIVATE_H
#define GAME_CARD_REWARD_PICKERS_PRIVATE_H

/*
 * Card reward item pickers (0x80209330..0x80209FA4): pick an item the
 * player does not own yet, in a shuffled order.
 */

#include "game/types/PlayerData.h"

struct ItemList {
    const int *items;
    int count;
};

extern "C" {
extern int g_roundIndex;
extern const ItemList g_rewardItemLists[2];
unsigned char PlayerData_HasItem(PlayerData *pd, int item, int mode);
void PlayerData_Reset(PlayerData *pd, int a);
unsigned char PlayerData_LoadFromCard(PlayerData *pd, void *src, int a);
unsigned char IsCardValid(void);
int Rand15(void);
int WrapInRange(int v, int lo, int hi);

extern int g_cardRewardItem;

int CardReward_GetItem(void);
int CardSnapshot_ResolveCommonItems(void **cards);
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
