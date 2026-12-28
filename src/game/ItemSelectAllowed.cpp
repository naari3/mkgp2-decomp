#include "game/ItemSelectAllowedPrivate.h"
#include "game/GameIds.h"
#include "game/ItemSelectAllowed.h"

/* .rodata 0x803DC378..0x803DC530: per cup/round item slots, the default
 * slots and the two debug strings, pooled off one base. */
const int g_roundItemTable[8][4][3] = {
    { /* CUP_MR */
        { ITEM_KAKUKAKU_TIYA, ITEM_TERESA, ITEM_TARAI },
        { ITEM_HARISENBON, ITEM_DEKATIBI_TIYA, ITEM_AMA_GUMO },
        { ITEM_KAKUKAKU_TIYA, ITEM_ONBORO_HANDLE, ITEM_RAI_UN },
        { ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER }
    },
    { /* CUP_DK */
        { ITEM_TARAI, ITEM_ONBORO_HANDLE, ITEM_TATUMAKI },
        { ITEM_MIDORI_KOURA, ITEM_TATUMAKI, ITEM_BLACK_KOURA },
        { ITEM_DENGEKI_STICK, ITEM_BLACK_KOURA, ITEM_SHIELD },
        { ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_BANANA_TRAIN }
    },
    { /* CUP_WC */
        { ITEM_TERESA, ITEM_HARISENBON, ITEM_NEBANEBA_OIL },
        { ITEM_TARAI, ITEM_BANANA, ITEM_KANNSYAKU_DAMA },
        { ITEM_ONBORO_HANDLE, ITEM_PIE, ITEM_ENRAKU },
        { ITEM_HARISENBON, ITEM_ENRAKU, ITEM_BANANA_HOU_2 }
    },
    { /* CUP_PC */
        { ITEM_TARAI, ITEM_HARISENBON, ITEM_JIGEN_BAKUDAN_SMALL },
        { ITEM_MEMAI_KIN, ITEM_JIGEN_BAKUDAN_SMALL, ITEM_GABYOU },
        { ITEM_TERESA, ITEM_TATUMAKI, ITEM_NEZUMI_BAKUDAN },
        { ITEM_TERESA, ITEM_NEZUMI_BAKUDAN, ITEM_KYODAIKA_KINOKO }
    },
    { /* CUP_KP */
        { ITEM_TERESA, ITEM_TARAI, ITEM_BANANA },
        { ITEM_YUKI_GUMO, ITEM_TATUMAKI, ITEM_GABYOU },
        { ITEM_YUKI_GUMO, ITEM_DOKU_BANANA_HOU_2, ITEM_DENGEKI_STICK },
        { ITEM_YUKI_GUMO, ITEM_DOKU_BANANA_HOU_2, ITEM_TOUMEI_KINOKO }
    },
    { /* CUP_RB */
        { ITEM_JIGEN_BAKUDAN_SMALL, ITEM_HARISENBON, ITEM_TARAI },
        { ITEM_DASH_KINOKO, ITEM_DASH_KINOKO, ITEM_DASH_KINOKO },
        { ITEM_DENGEKI_STICK, ITEM_DENGEKI_STICK, ITEM_DENGEKI_STICK },
        { ITEM_TATUMAKI, ITEM_ITEM_FUUIN_MISILE, ITEM_HANSYA_SHIELD }
    },
    { /* CUP_YI */
        { ITEM_KAKUKAKU_TIYA, ITEM_TARAI, ITEM_HARISENBON },
        { ITEM_TERESA, ITEM_DEKATIBI_TIYA, ITEM_OJAMA_FRAME },
        { ITEM_ONBORO_HANDLE, ITEM_OJAMA_FRAME, ITEM_KAMEN },
        { ITEM_OJAMA_FRAME, ITEM_USA_MIMI, ITEM_KAMEN }
    },
    { /* CUP_DN */
        { ITEM_DEKATIBI_TIYA, ITEM_HARISENBON, ITEM_TARAI },
        { ITEM_KAKUKAKU_TIYA, ITEM_TERESA, ITEM_GUNYA_GUMMI },
        { ITEM_KAKUKAKU_TIYA, ITEM_GUNYA_GUMMI, ITEM_PUMP },
        { ITEM_GUNYA_GUMMI, ITEM_PUMP, ITEM_BIKURI_HAKO }
    }
};

/* 1 on an item-select round with a card in (the player picks the items);
 * otherwise g_roundItemChoices gets the round's three items and the result
 * is 0. */
unsigned char IsItemSelectAllowed(void) {
    int selected[3] = {ITEM_MIDORI_KOURA, ITEM_TERESA, ITEM_TARAI};
    /* Enum-typed, so each is read once and kept (docs/thread_tips.md, "An
     * enum-typed local is not propagated"). */
    enum CupId cup;
    enum RoundIndex round;
    g_roundItemChoices[0] = selected[0];
    g_roundItemChoices[1] = selected[1];
    g_roundItemChoices[2] = selected[2];
    DebugPrintf("IsItemSelect : %d\n", IsItemSelectRound() == 1 ? 1 : 0);
    DebugPrintf("getCardUse   : %d\n", g_cardUse == 1 ? 1 : 0);
    if (IsItemSelectRound() == 1 && g_cardUse == 1) {
        return 1;
    }
    cup = (CupId)g_cupId;
    round = (RoundIndex)g_roundIndex;
    selected[0] = SelectRoundItem(g_roundItemTable, cup, round, 0);
    selected[1] = SelectRoundItem(g_roundItemTable, cup, round, 1);
    selected[2] = SelectRoundItem(g_roundItemTable, cup, round, 2);
    g_roundItemChoices[0] = selected[0];
    g_roundItemChoices[1] = selected[1];
    g_roundItemChoices[2] = selected[2];
    return 0;
}
