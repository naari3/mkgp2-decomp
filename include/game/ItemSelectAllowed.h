#ifndef GAME_ITEMSELECTALLOWED_H
#define GAME_ITEMSELECTALLOWED_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

unsigned char IsItemSelectAllowed(void);

}

#include "game/types/PlayerData.h"
#include "game/GameIds.h"
#include "game/Debug.h"

/* The original rodata block combines eight cups, four rounds, three slots,
 * the default slot IDs, and two diagnostic format strings. */
#include "game/clGame.h"
#include "game/PlayerData.h"

/* The rounds whose items the player picks with a card in (the debug string
 * calls it IsItemSelect): every fourth round, the Koopa cup, and the first
 * round of the RB cup. */
static inline unsigned char IsItemSelectRound(void) {
    if (g_roundIndex == 3 || g_roundIndex == 7) return 1;
    if (g_cupId == CUP_KP) return 1;
    if (g_cupId == CUP_RB && (g_roundIndex == 0 || g_roundIndex == 4)) return 1;
    return 0;
}
static inline int SelectRoundItem(const int (*table)[4][3], int cup, int round, int slot) {
    int item, replacement, c, r;
    if (cup < CUP_MR || cup > CUP_DN) return ITEM_MIDORI_KOURA;
    if (round < 0 || round > 7) return ITEM_MIDORI_KOURA;
    c = cup - CUP_MR;
    r = round;
    if (round >= 4) r = round - 4;
    item = table[c][r][slot];
    if (g_cardUse == 1) {
        PlayerData *player = &g_playerData;
        replacement = 0;
        if (item == ITEM_TARAI) replacement = ITEM_GOLD_TARAI;
        else if (item == ITEM_BANANA) replacement = ITEM_GOLD_BANANA;
        else if (item == ITEM_MIDORI_KOURA) replacement = ITEM_GOLD_KOURA;
        if (replacement != 0 && player->HasItem(replacement) == 1)
            item = replacement;
    }
    return item;
}

#endif /* GAME_ITEMSELECTALLOWED_H */
