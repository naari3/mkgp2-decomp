#ifndef GAME_ITEM_POOLS_H
#define GAME_ITEM_POOLS_H

/* The items a card can hold, by kind. A static const of a shared header:
 * CardSaveData_Parser.cpp and card2.cpp each have a copy behind their
 * sSpeedCurves (game/speed_curves.h). */
#include "game/GameIds.h"

static const int sItemPoolNormal[61] = {
    ITEM_TARAI, ITEM_TERESA, ITEM_HARISENBON, ITEM_KAKUKAKU_TIYA,
    ITEM_DEKATIBI_TIYA, ITEM_ONBORO_HANDLE, ITEM_JIGEN_BAKUDAN_SMALL, ITEM_MIDORI_KOURA,
    ITEM_BANANA, ITEM_TATUMAKI, ITEM_GABYOU, ITEM_NEBANEBA_OIL,
    ITEM_PIE, ITEM_DENGEKI_STICK, ITEM_AMA_GUMO, ITEM_RAI_UN,
    ITEM_ONCHI_SPEAKER, ITEM_KLAXON, ITEM_BLACK_KOURA, ITEM_SHIELD,
    ITEM_NURUNURU_KINOKO, ITEM_HEAVY_KINOKO, ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU,
    ITEM_DOKU_BANANA_HOU_2, ITEM_HIGH_BEAM, ITEM_MEMAI_KIN, ITEM_KYUUSYUU_KINOKO,
    ITEM_KYODAIKA_KINOKO, ITEM_AKIKAN, ITEM_YUKI_GUMO, ITEM_MAGIC_HAND,
    ITEM_TOUMEI_KINOKO, ITEM_JUMP_FUUIN_MISILE, ITEM_POOKA, ITEM_ITEM_FUUIN_MISILE,
    ITEM_KINOKO_HOU_2, ITEM_HANSYA_SHIELD, ITEM_RAKUGAKI_PEN, ITEM_JIGEN_BAKUDAN_BIG,
    ITEM_HANDLE_KIN, ITEM_ITEM_FUUIN_MISILE, ITEM_RAKUGAKI_PEN, ITEM_YUKI_GUMO,
    ITEM_BANANA_HOU_2, ITEM_BLACK_KOURA, ITEM_AKIKAN, ITEM_MAGIC_HAND,
    ITEM_KINOKO_HOU_2, ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_HIGH_BEAM,
    ITEM_TOUMEI_KINOKO, ITEM_KYODAIKA_KINOKO, ITEM_HEAVY_KINOKO, ITEM_MEMAI_KIN,
    ITEM_KYUUSYUU_KINOKO, ITEM_SHIELD, ITEM_HANSYA_SHIELD, ITEM_JUMP_FUUIN_MISILE,
    ITEM_NURUNURU_KINOKO,
};
static const int sItemPoolNamco[5] = {
    ITEM_POWER_ESA, ITEM_PIKOPIKO_HAMMER, ITEM_RARRY_X, ITEM_FAIRY,
    ITEM_BOSS_GARAGA,
};

/* Alias item ids (g_itemAliasTable's third column), nearly all of them the
 * aliases of the normal pool's items in that pool's order (the first is
 * RARRY_X's alias; 0x9F and 0x5E are plain ids). The six-entry table below
 * holds the aliases of the Namco pool's items. */
static const int sItemPoolNormalAlias[44] = {
    256, 169, 172, 176, 173, 174, 175, 185, 159, 160,
    161, 178, 179, 168, 180, 192, 181, 205, 177, 204,
    163, 186, 187, 189, 203, 182, 166, 162, 184, 190,
    191, 183, 170, 167, 197, 199, 200, 188, 196, 201,
    202, 194, 198, 94
};
static const int sItemPoolNamcoAlias[6] = {
    258, 252, 254, 253, 257, 254
};
static const int sItemPoolTripleA[6] = {
    ITEM_TRIPLE_SHELL, ITEM_TRIPLE_BANANA, ITEM_TRIPLE_TARAI, ITEM_TRIPLE_ENMAKU,
    ITEM_TRIPLE_TERESA, ITEM_TRIPLE_PIE,
};
static const int sItemPoolTripleB[6] = {
    ITEM_TRIPLE_GABYOU, ITEM_TRIPLE_KAKUKAKU_TIYA, ITEM_TRIPLE_HARISENBON, ITEM_TRIPLE_TATUMAKI,
    ITEM_TRIPLE_KURO_KOURA, ITEM_TRIPLE_RAKUGAKI_PEN,
};

/* The item pools by kind; the last list is the three gold items at the start. */
static const struct CardPoolItemLists { int gold[3]; struct { const void *items; int count; } lists[7]; } sItemPoolLists = {
    {ITEM_GOLD_KOURA, ITEM_GOLD_BANANA, ITEM_GOLD_TARAI}, {
        {sItemPoolNormal, 61},
        {sItemPoolNormalAlias, 44},
        {sItemPoolTripleA, 6},
        {sItemPoolTripleB, 6},
        {sItemPoolNamco, 5},
        {sItemPoolNamcoAlias, 6},
        {&sItemPoolLists, 3},
    }
};

#endif /* GAME_ITEM_POOLS_H */
