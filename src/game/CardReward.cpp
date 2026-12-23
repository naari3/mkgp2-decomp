#include "game/CardRewardPickersPrivate.h"
#include "game/GameIds.h"

/* Card reward pickers and their tables (0x80209330..0x80209FA4), one file:
 * the five former units share the helpers below and the .data tables. */
extern "C" {
extern int g_cardRewardPicked;

int CardReward_GetPicked(void) {
    return g_cardRewardPicked;
}
}

static inline int *MakeShuffledItems(int *table, int count) {
    int *items = new int[count];
    bool *used = new bool[count];
    for (int i = 0; i < count; i++) {
        items[i] = -1;
        used[i] = 0;
    }
    for (int i = 0; i < count; i++) {
        int r = Rand15() % count;
        while (used[r] == 1) {
            r = WrapInRange(r + 1, 0, count - 1);
        }
        used[r] = 1;
        items[i] = table[r];
    }
    delete[] used;
    return items;
}

int CardReward_PickForCategory(int cat) {
    if (cat < 0 || cat >= 13) {
        return -1;
    }
    PlayerData *pd = &g_playerData;
    int result = -1;
    if (!PlayerData_HasItem(pd, 0x24, 0)) {
        result = 0x24;
    }
    if (result < 0) {
        int *ids = new int[5];
        Shuffle(ids, g_cardRewardCategoryItems + cat * 5, 5);
        for (int i = 0; i < 5; i++) {
            if (!PlayerData_HasItem(pd, ids[i], 0)) {
                result = ids[i];
                break;
            }
        }
        delete[] ids;
    }
    if (result < 0) {
        int *ids = MakeShuffledItems(g_cardRewardCategoryItems, 65);
        for (int i = 0; i < 65; i++) {
            if (!PlayerData_HasItem(pd, ids[i], 0)) {
                result = ids[i];
                break;
            }
        }
        delete[] ids;
    }
    g_cardRewardPicked = result;
    return result;
}


static inline bool HasAllItems(PlayerData *pd) {
    for (unsigned int k = 0; k < sizeof(g_rewardItemLists) / sizeof(g_rewardItemLists[0]); k++) {
        const RewardItemList &l = g_rewardItemLists[k];
        int j = l.count;
        while (j-- > 0) {
            if (!PlayerData_HasItem(pd, l.items[j], 1)) {
                return false;
            }
        }
    }
    return true;
}

static inline int CountOwners(PlayerData **snaps, int item) {
    int count = 0;
    for (int j = 0; j < 4; j++) {
        if (snaps[j] && PlayerData_HasItem(snaps[j], item, 1) == 1) {
            count++;
        }
    }
    return count;
}

int CardSnapshot_ResolveCommonItems(void **cards) {
    if (!CardOK()) {
        return 0;
    }
    PlayerData *snaps[4];
    int result = -1;
    int valid = 0;
    for (int i = 0; i < 4; i++) {
        snaps[i] = 0;
        if (cards[i]) {
            snaps[i] = new PlayerData;
            snaps[i]->Reset(0);
            if (PlayerData_LoadFromCard(snaps[i], cards[i], 0) == 1) {
                valid++;
            } else {
                delete snaps[i];
                snaps[i] = 0;
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if (snaps[i]) {
            if (HasAllItems(snaps[i]) == 1) {
                delete snaps[i];
                valid--;
                snaps[i] = 0;
            }
        }
    }
    if (valid <= 0) {
        return -1;
    }
    int category = g_roundIndex >= 4 ? 1 : 0;
    int n = g_rewardItemLists[category].count;
    int *ids = new int[n];
    Shuffle(ids, g_rewardItemLists[category].items, n);
    int found[4];
    for (int i = 0; i < 4; i++) found[i] = 0;
    for (int i = 0; i < n; i++) {
        int item = ids[i];
        int c = CountOwners(snaps, item);
        if (c < valid && found[c] == 0) {
            found[c] = item;
        }
    }
    delete[] ids;
    for (int i = 0; i < 4; i++) {
        if (found[i] != 0) {
            result = found[i];
            break;
        }
    }
    for (int i = 0; i < 4; i++) {
        delete snaps[i];
    }
    return result;
}

int CardReward_GetItem(void) {
    if (!CardOK()) {
        return 0;
    }
    return g_cardRewardItem;
}


extern "C" int g_cardRewardRoundItems[32];

int CardReward_Pick(int a, int b) {
    if (!CardOK()) {
        return 0;
    }
    if (a < 1 || a > 8) {
        return 0;
    }
    if (b < 0 || b > 7) {
        return 0;
    }
    int result = 0;
    int row = a - 1;
    int cls = g_ccClass;
    int cc = cls == 2 ? 2 : 0;
    cc += b >= 4 ? 1 : 0;
    switch (cc) {
    case 0:
        if (PlayerData_HasReachedRound(&g_playerData, cls, a, b) == 1) {
            result = g_cardRewardRandomItem;
        } else {
            result = (g_cardRewardRoundItems + row * 4)[b];
            if (PlayerData_HasItem(&g_playerData, result, 0) == 1) {
                result = g_cardRewardRandomItem;
            }
        }
        break;
    case 1:
        if (b == 7 && !PlayerData_HasReachedRound(&g_playerData, cls, a, 7)) {
            result = g_cardRewardRandomItem;
        }
        break;
    case 2:
        result = g_cardRewardRandomItem;
        break;
    case 3:
        if (b == 7 && !PlayerData_HasReachedRound(&g_playerData, cls, a, 7)) {
            result = g_cardRewardRandomItem;
        }
        break;
    }
    g_cardRewardItem = result;
    return result;
}


// Shared reward tables: 0x804EC568..0x804EC754.
// The category table is also read by the preceding picker TU.
extern "C" {
/* The picks of the last roll, -1 for none. */
int g_cardRewardCommonItems = -1;
int g_cardRewardRandomItem = -1;
int g_cardRewardItem = -1;
int g_cardRewardPicked = -1;
int g_cardRewardRoundItems[32] = {
    115, 113, 60, 44, 62, 34, 155, 29,
    105, 64, 108, 82, 49, 150, 25, 48,
    114, 109, 28, 89, 116, 110, 35, 85,
    148, 147, 149, 153, 152, 157, 151, 154
};
int g_cardRewardCategoryItems[65] = {
    2, 68, 38, 95, 77, 1, 67, 37,
    96, 77, 11, 81, 13, 117, 76, 10,
    86, 12, 120, 66, 18, 111, 20, 65,
    59, 3, 88, 24, 71, 72, 6, 52,
    19, 55, 42, 9, 119, 17, 56, 122,
    4, 97, 39, 118, 107, 5, 97, 39,
    118, 107, 7, 121, 15, 106, 33, 136,
    137, 138, 139, 140, 142, 143, 144, 145,
    146
};
static int specialItems[4] = {
    155, 150, 48, 109
};
static int specialRows[4] = {
    2, 4, 4, 5
};
static int specialCols[4] = {
    2, 1, 3, 1
};
/* Drawn from instead of the round items from round 5 on (g_roundIndex >= 4). */
int g_cardRewardLateRoundItems[14] = {
    123, 124, 127, 128, 129, 126, 130, 131,
    132, 133, 134, 135, 94, 47
};
/* The pickers' own copy of the round items, then the lists they draw from. */
static int sPickerRoundItems[32] = {
    115, 113, 60, 44, 62, 34, 155, 29,
    105, 64, 108, 82, 49, 150, 25, 48,
    114, 109, 28, 89, 116, 110, 35, 85,
    148, 147, 149, 153, 152, 157, 151, 154
};
RewardItemList g_rewardItemLists[2] = {
    { sPickerRoundItems, 32 },
    { g_cardRewardLateRoundItems, 14 }
};
}

void CardReward_RollRandomItem(void) {
    char buf[0x45];
    void *cards[4] = {0, 0, 0, 0};
    cards[0] = buf;
    card_pack(&g_playerData, buf, 1);
    g_cardRewardCommonItems = CardSnapshot_ResolveCommonItems(cards);
    int result = -1;
    PlayerData *pd = &g_playerData;
    int list[4] = {0, 0, 0, 0};
    const int *tbl;
    int n;
    int round = g_roundIndex;
    if (g_ccClass == CCCLASS_150) {
        if (round >= 4) {
            tbl = g_cardRewardLateRoundItems;
            n = 14;
        } else {
            tbl = g_cardRewardRoundItems;
            n = 32;
        }
    } else if (round >= 4) {
        tbl = g_cardRewardLateRoundItems;
        n = 14;
    } else {
        {
            PlayerData *pd;
            const int *cols;
            int k;
            const int *rows;
            const int *items;
            int i;
            pd = &g_playerData;
            items = specialItems;
            cols = specialCols;
            rows = specialRows;
            k = 0;
            for (i = 0; i < 4; i++) {
                if (!PlayerData_HasItem(pd, items[i], 0) &&
                    PlayerData_HasReachedRound(pd, 0, rows[i], cols[i]) &&
                    PlayerData_HasReachedRound(pd, 1, rows[i], cols[i])) {
                    list[k++] = items[i];
                }
            }
        }
        tbl = list;
        n = 4;
    }
    int *ids = new int[n];
    Shuffle(ids, tbl, n);
    for (int i = 0; i < n; i++) {
        if (!PlayerData_HasItem(pd, ids[i], 0)) {
            result = ids[i];
            break;
        }
    }
    delete[] ids;
    g_cardRewardRandomItem = result;
}
