/* Card reward pickers and their tables (0x80209330..0x80209FA4): which item
 * a race or a character's card earns (CardReward_Pick, _PickForCharacter,
 * _RollRandomItem, CardSnapshot_ResolveCommonItems), and the last pick
 * (CardReward_GetPicked, _GetItem). */
#include "game/PlayerDataCard.h"
#include "game/CardTrack.h"
#include "game/GameIds.h"
#include "game/types/PlayerData.h"
#include "game/SpriteGroupCreate.h"
#include "game/PlayerData.h"
#include "game/Rand.h"
#include "game/WrapInRange.h"
#include "game/CardReward.h"

/*
 * game/CardReward.cpp (0x80209330..0x80209FA4): the card reward item
 * pickers, which pick an item the player does not own yet in a shuffled
 * order, and the reward tables they read.
 */

/* One reward table: g_rewardItemLists[0] for rounds 0..3, [1] for 4..7. */
struct RewardItemList {
    const int *items;
    int count;
};

extern "C" {
extern int g_roundIndex;
extern RewardItemList g_rewardItemLists[2];

extern int g_cardRewardItem;

extern int g_cardRewardPicked;
extern int g_cardRewardCharaItems[65];
extern enum CcClass g_ccClass;
extern int g_cardRewardCommonItems;
extern int g_cardRewardRandomItem;
}

static inline bool CardOK() {
    if (IsCardPlayAvailable()) {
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

extern "C" int g_cardRewardRoundItems[32];

// The reward tables: 0x804EC568..0x804EC754. g_rewardItemLists (further
// down) is read by CardSnapshot_ResolveCommonItems above.
extern "C" {
/* The picks of the last roll, -1 for none. */
int g_cardRewardCommonItems = -1;
int g_cardRewardRandomItem = -1;
int g_cardRewardItem = -1;
int g_cardRewardPicked = -1;
int g_cardRewardRoundItems[32] = {
    ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER, ITEM_KLAXON,
    ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_BANANA_TRAIN, ITEM_HEAVY_KINOKO,
    ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2, ITEM_HIGH_BEAM,
    ITEM_MEMAI_KIN, ITEM_NEZUMI_BAKUDAN, ITEM_KYODAIKA_KINOKO, ITEM_HANDLE_KIN,
    ITEM_YUKI_GUMO, ITEM_DOKU_BANANA_HOU_2, ITEM_TOUMEI_KINOKO, ITEM_JUMP_FUUIN_MISILE,
    ITEM_ITEM_FUUIN_MISILE, ITEM_KINOKO_HOU_2, ITEM_HANSYA_SHIELD, ITEM_RAKUGAKI_PEN,
    ITEM_OJAMA_FRAME, ITEM_KAMEN, ITEM_USA_MIMI, ITEM_SUPER_STAR,
    ITEM_GUNYA_GUMMI, ITEM_PUMP, ITEM_BIKURI_HAKO, ITEM_MAGNET
};
/* Five items per character (CardReward_PickForCharacter). */
int g_cardRewardCharaItems[65] = {
    /* CHARA_MARIO */ ITEM_HAMMER_M, ITEM_BLOCK_M, ITEM_SPECIAL_COIN_M, ITEM_FIRE_BALL_M, ITEM_WANWAN,
    /* CHARA_LUIGI */ ITEM_HAMMER_L, ITEM_BLOCK_L, ITEM_SPECIAL_COIN_L, ITEM_FIRE_BALL_L, ITEM_WANWAN,
    /* CHARA_WARIO */ ITEM_BIYOYON_PUNCH, ITEM_ONARA, ITEM_NINNIKU, ITEM_HANAKUSO_BAKUDAN, ITEM_BOM_HEI,
    /* CHARA_PEACH */ ITEM_FRYING_PAN, ITEM_PAKKUN_FLOWER, ITEM_CAKE, ITEM_PRINCESS_BIRD, ITEM_HEART,
    /* CHARA_BOWSER */ ITEM_HONOO_NO_MOTO, ITEM_KILLER_2, ITEM_NIKU, ITEM_KUPPA_NO_KOURA, ITEM_DOSSUN,
    /* CHARA_TOAD */ ITEM_KINOKO_HAMMER, ITEM_KINOKO_NO_KONA, ITEM_GENKI_KINOKO, ITEM_DOKU_KINOKO, ITEM_GENKAKU_KINOKO,
    /* CHARA_DK */ ITEM_10T_HAMMER, ITEM_JUMBO_BANANA, ITEM_OISII_BANANA, ITEM_TARU, ITEM_CONGA,
    /* CHARA_YOSHI */ ITEM_HARISEN, ITEM_NAZO_NO_TAMAGO, ITEM_MELON, ITEM_GOROGOR_TAMAGO, ITEM_BERO,
    /* CHARA_PACMAN */ ITEM_PIKOPIKO_HAMMER, ITEM_RARRY_X, ITEM_FAIRY, ITEM_POOKA, ITEM_BOSS_GARAGA,
    /* CHARA_MSPACMAN */ ITEM_PIKOPIKO_HAMMER_W, ITEM_RARRY_X, ITEM_FAIRY, ITEM_POOKA, ITEM_BOSS_GARAGA,
    /* CHARA_BLINKY */ ITEM_MONSTER_HAMMER, ITEM_BIKUURI_BALL, ITEM_MONSTER_ESA, ITEM_PETIT_MONSTER, ITEM_REIKONKA,
    /* CHARA_WALUIGI */ ITEM_HIGE_MISSILE, ITEM_SPANNER, ITEM_NISE_MARIO_COIN, ITEM_EIYO_DRINK, ITEM_UNIBO,
    /* CHARA_MAMETCH */ ITEM_MAME_BLOCK, ITEM_DODEKA_ENPITU, ITEM_BAGUBAGUTI, ITEM_MAME_DRINK, ITEM_TIBIKKO_GUSURI
};
static int specialItems[4] = {
    ITEM_BANANA_TRAIN, ITEM_NEZUMI_BAKUDAN, ITEM_HANDLE_KIN, ITEM_DOKU_BANANA_HOU_2
};
/* The cup (CupId) and round that unlock each special item. */
static int specialRows[4] = {
    2, 4, 4, 5
};
static int specialCols[4] = {
    2, 1, 3, 1
};
/* Drawn from instead of the round items from round 5 on (g_roundIndex >= ROUND_INDEX_URA_FIRST). */
int g_cardRewardLateRoundItems[14] = {
    ITEM_TRIPLE_SHELL, ITEM_TRIPLE_BANANA, ITEM_TRIPLE_TARAI, ITEM_TRIPLE_ENMAKU,
    ITEM_TRIPLE_TERESA, ITEM_TRIPLE_PIE, ITEM_TRIPLE_GABYOU, ITEM_TRIPLE_KAKUKAKU_TIYA,
    ITEM_TRIPLE_HARISENBON, ITEM_TRIPLE_RAKUGAKI_PEN, ITEM_TRIPLE_TATUMAKI, ITEM_TRIPLE_KURO_KOURA,
    ITEM_WARAI_BUKURO, ITEM_JIGEN_BAKUDAN_BIG
};
/* The pickers' own copy of the round items, then the lists they draw from. */
static int sPickerRoundItems[32] = {
    ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER, ITEM_KLAXON,
    ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_BANANA_TRAIN, ITEM_HEAVY_KINOKO,
    ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2, ITEM_HIGH_BEAM,
    ITEM_MEMAI_KIN, ITEM_NEZUMI_BAKUDAN, ITEM_KYODAIKA_KINOKO, ITEM_HANDLE_KIN,
    ITEM_YUKI_GUMO, ITEM_DOKU_BANANA_HOU_2, ITEM_TOUMEI_KINOKO, ITEM_JUMP_FUUIN_MISILE,
    ITEM_ITEM_FUUIN_MISILE, ITEM_KINOKO_HOU_2, ITEM_HANSYA_SHIELD, ITEM_RAKUGAKI_PEN,
    ITEM_OJAMA_FRAME, ITEM_KAMEN, ITEM_USA_MIMI, ITEM_SUPER_STAR,
    ITEM_GUNYA_GUMMI, ITEM_PUMP, ITEM_BIKURI_HAKO, ITEM_MAGNET
};
RewardItemList g_rewardItemLists[2] = {
    { sPickerRoundItems, 32 },
    { g_cardRewardLateRoundItems, 14 }
};
}

/* Rolls g_cardRewardRandomItem for the current round: an item not yet
 * owned, drawn from the late list from round 5 on, else from the round
 * items in 150cc, else from the four special items whose round the player
 * has reached in both 50cc and 100cc; -1 when none is left. Also sets
 * g_cardRewardCommonItems from this card alone. */
void CardReward_RollRandomItem(void) {
    CardRow buf;
    CardRow *cards[4] = { 0, 0, 0, 0 };
    cards[0] = &buf;
    card_pack(&g_playerData, buf, 1);
    g_cardRewardCommonItems = CardSnapshot_ResolveCommonItems(cards);
    int result = -1;
    PlayerData *pd = &g_playerData;
    int list[4] = { 0, 0, 0, 0 };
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

/* The reward for round (0-7, 4-7 the ura rounds) of cup, kept in
 * g_cardRewardItem. 50/100cc front rounds give the round's own item, or the
 * random roll when that round was reached before or the item is owned;
 * 150cc front rounds always give the random roll; ura rounds give the
 * random roll only for a first clear of round 7. 0 for none. */
int CardReward_Pick(int cup, int round) {
    if (!CardOK()) {
        return 0;
    }
    if (cup < CUP_MR || cup > CUP_DN) {
        return 0;
    }
    if (round < 0 || round > 7) {
        return 0;
    }
    int result = 0;
    int row = cup - CUP_MR;
    int cls = g_ccClass;
    /* 0: 50/100cc, 1: 50/100cc reverse (ura) rounds, 2: 150cc, 3: 150cc ura */
    int table = cls == CCCLASS_150 ? 2 : 0;
    table += round >= 4 ? 1 : 0;
    switch (table) {
    case 0:
        if (PlayerData_HasReachedRound(&g_playerData, cls, cup, round) == 1) {
            result = g_cardRewardRandomItem;
        } else {
            result = (g_cardRewardRoundItems + row * 4)[round];
            if (PlayerData_HasItem(&g_playerData, result, 0) == 1) {
                result = g_cardRewardRandomItem;
            }
        }
        break;
    case 1:
        if (round == 7 && !PlayerData_HasReachedRound(&g_playerData, cls, cup, 7)) {
            result = g_cardRewardRandomItem;
        }
        break;
    case 2:
        result = g_cardRewardRandomItem;
        break;
    case 3:
        if (round == 7 && !PlayerData_HasReachedRound(&g_playerData, cls, cup, 7)) {
            result = g_cardRewardRandomItem;
        }
        break;
    }
    g_cardRewardItem = result;
    return result;
}

/* The item the last CardReward pick chose, 0 when the card system is not
 * usable. */
int CardReward_GetItem(void) {
    if (!CardOK()) {
        return 0;
    }
    return g_cardRewardItem;
}

inline bool PlayerData::HasAllItems() {
    for (unsigned int k = 0; k < sizeof(g_rewardItemLists) / sizeof(g_rewardItemLists[0]); k++) {
        const RewardItemList &l = g_rewardItemLists[k];
        int j = l.count;
        while (j-- > 0) {
            if (!PlayerData_HasItem(this, l.items[j], 1)) {
                return false;
            }
        }
    }
    return true;
}

/* How many of the loaded cards own item. */
static int CountOwners(PlayerData **snaps, int item) {
    int count = 0;
    for (int j = 0; j < 4; j++) {
        if (snaps[j] && PlayerData_HasItem(snaps[j], item, 1) == 1) {
            count++;
        }
    }
    return count;
}

/* Loads each of the up to four cards into a scratch PlayerData and drops
 * the unreadable ones and those that own every reward item. Of the round
 * items (the late list from round 5 on), in random order, returns one that
 * the fewest of the remaining cards own and at least one lacks; -1 when no
 * card remains or none qualifies, 0 when the card system is not usable. */
int CardSnapshot_ResolveCommonItems(CardRow **cards) {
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
            if (snaps[i]->HasAllItems() == 1) {
                delete snaps[i];
                valid--;
                snaps[i] = 0;
            }
        }
    }
    if (valid <= 0) {
        return -1;
    }
    int category = g_roundIndex >= ROUND_INDEX_URA_FIRST ? 1 : 0;
    int n = g_rewardItemLists[category].count;
    int *ids = new int[n];
    Shuffle(ids, g_rewardItemLists[category].items, n);
    int found[4];
    for (int i = 0; i < 4; i++) {
        found[i] = 0;
    }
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

/* A new array with table's count items in random order; the caller deletes
 * it. */
static int *MakeShuffledItems(int *table, int count) {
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

/* The item character chara's card earns: the star while the player lacks
 * it, else one of the character's five items not yet owned, else any
 * character's item not yet owned, each in random order; -1 when every one
 * is owned or chara is out of range. Kept in g_cardRewardPicked. */
int CardReward_PickForCharacter(int chara) {
    if (chara < 0 || chara >= CHARA_COUNT) {
        return -1;
    }
    PlayerData *pd = &g_playerData;
    int result = -1;
    if (!PlayerData_HasItem(pd, ITEM_STAR, 0)) {
        result = ITEM_STAR;
    }
    if (result < 0) {
        int *ids = new int[5];
        Shuffle(ids, g_cardRewardCharaItems + chara * 5, 5);
        for (int i = 0; i < 5; i++) {
            if (!PlayerData_HasItem(pd, ids[i], 0)) {
                result = ids[i];
                break;
            }
        }
        delete[] ids;
    }
    if (result < 0) {
        int *ids = MakeShuffledItems(g_cardRewardCharaItems, 65);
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

int CardReward_GetPicked(void) {
    return g_cardRewardPicked;
}
