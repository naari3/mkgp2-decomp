/*
 * The player record file, 0x801D5D68..0x801D7920: the original is a C++ file,
 * "game/card2.cpp" in its debug strings, built with -inline deferred,noauto, so its
 * functions are emitted last-defined first: the definitions below the data
 * stand in reverse address order (Reset first, GetCoinMilage last). The data
 * keeps its parse order: the item grant tables with the unit's pool (.rodata
 * 0x8039C718), the default player names, PlayerData_Construct's {0,0,0}
 * template, then the card field tables. The functions keep C linkage.
 * PlayerDataCard.cpp before it reads the same pools, but the GC/1.2.5n unit
 * PlayerData_AllCupsCleared3rd sits between the two.
 */
#include "game/clsound/ClSound.h"
#include "game/GameIds.h"
#include "game/types/PlayerData.h"

extern "C" {


#define PAIR(a, b) (p->unlockFlags[a] == 1 && p->unlockFlags[b] == 1)

static inline int ExcludePairs(PlayerData *p, int n) {
    if (PAIR(0x3D, 0x3E)) {
        n--;
    }
    if (PAIR(0x3F, 0x40)) {
        n--;
    }
    if (PAIR(0x41, 0x42)) {
        n--;
    }
    if (PAIR(0x43, 0x44)) {
        n--;
    }
    if (PAIR(0x64, 0x65)) {
        n--;
    }
    return n;
}


#include "game/PlayerData_GrantItemPrivate.h"
#include "game/types/shared_data.h"
/* Shared player-card constant pool, 0x8039C718..0x8039D8C0. */
extern const float PlayerData_GrantItem_rodata_8039C718[255] = {
    1.0f, 0.699999988079071f, 0.8999999761581421f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f,
    66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f,
    66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f,
    66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f,
    0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f,
    66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f,
    66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
    66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f,
    66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f,
    66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f,
    66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f,
    0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f,
    66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f,
    66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
    66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f,
    66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f,
    66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f,
    66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f,
    0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f,
    66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f,
    66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
    66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f,
    83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f,
    83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f,
    83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f,
    0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f,
    83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f,
    83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
    83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f,
    83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f,
    83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f,
    83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f,
};
SHARED_STATIC const int g_grantItemPoolNormal[61] = {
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
SHARED_STATIC const int g_grantItemPoolNamco[5] = {
    ITEM_POWER_ESA, ITEM_PIKOPIKO_HAMMER, ITEM_RARRY_X, ITEM_FAIRY,
    ITEM_BOSS_GARAGA,
};
/* Alias item ids (g_itemAliasTable's third column), nearly all of them the
 * aliases of the normal pool's items in that pool's order (the first is
 * RARRY_X's alias; 0x9F and 0x5E are plain ids). The six-entry table below
 * holds the aliases of the Namco pool's items. */
SHARED_STATIC const int g_grantItemPoolNormalAlias[44] = {
    256, 169, 172, 176, 173, 174, 175, 185,
    159, 160, 161, 178, 179, 168, 180, 192,
    181, 205, 177, 204, 163, 186, 187, 189,
    203, 182, 166, 162, 184, 190, 191, 183,
    170, 167, 197, 199, 200, 188, 196, 201,
    202, 194, 198, 94,
};
SHARED_STATIC const int g_grantItemPoolNamcoAlias[6] = {
    258, 252, 254, 253, 257, 254,
};
SHARED_STATIC const int g_grantItemPoolTripleA[6] = {
    ITEM_TRIPLE_SHELL, ITEM_TRIPLE_BANANA, ITEM_TRIPLE_TARAI, ITEM_TRIPLE_ENMAKU,
    ITEM_TRIPLE_TERESA, ITEM_TRIPLE_PIE,
};
SHARED_STATIC const int g_grantItemPoolTripleB[6] = {
    ITEM_TRIPLE_GABYOU, ITEM_TRIPLE_KAKUKAKU_TIYA, ITEM_TRIPLE_HARISENBON, ITEM_TRIPLE_TATUMAKI,
    ITEM_TRIPLE_KURO_KOURA, ITEM_TRIPLE_RAKUGAKI_PEN,
};
SHARED_STATIC const UnlockCategories g_grantItemPoolLists = {
    {ITEM_GOLD_KOURA, ITEM_GOLD_BANANA, ITEM_GOLD_TARAI}, {
        {g_grantItemPoolNormal, 61}, {g_grantItemPoolNormalAlias, 44}, {g_grantItemPoolTripleA, 6},
        {g_grantItemPoolTripleB, 6}, {g_grantItemPoolNamco, 5}, {g_grantItemPoolNamcoAlias, 6},
        {g_grantItemPoolLists.gold, 3}
    }
};
extern const int kItemBaseIdTable[PLAYERDATA_ITEM_COUNT] = {
    ITEM_TARAI, ITEM_TERESA, ITEM_HARISENBON, ITEM_KAKUKAKU_TIYA,
    ITEM_DEKATIBI_TIYA, ITEM_ONBORO_HANDLE, ITEM_MIDORI_KOURA, ITEM_TATUMAKI,
    ITEM_BANANA, ITEM_GABYOU, ITEM_NEBANEBA_OIL, ITEM_PIE,
    ITEM_JIGEN_BAKUDAN_SMALL, ITEM_DENGEKI_STICK, ITEM_AMA_GUMO, ITEM_RAI_UN,
    ITEM_ONCHI_SPEAKER, ITEM_KLAXON, ITEM_BLACK_KOURA, ITEM_SHIELD,
    ITEM_BANANA_TRAIN, ITEM_HEAVY_KINOKO, ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU,
    ITEM_BANANA_HOU_2, ITEM_HIGH_BEAM, ITEM_MEMAI_KIN, ITEM_NEZUMI_BAKUDAN,
    ITEM_KYODAIKA_KINOKO, ITEM_HANDLE_KIN, ITEM_YUKI_GUMO, ITEM_DOKU_BANANA_HOU_2,
    ITEM_TOUMEI_KINOKO, ITEM_JUMP_FUUIN_MISILE, ITEM_ITEM_FUUIN_MISILE, ITEM_KINOKO_HOU_2,
    ITEM_HANSYA_SHIELD, ITEM_RAKUGAKI_PEN, ITEM_OJAMA_FRAME, ITEM_KAMEN,
    ITEM_USA_MIMI, ITEM_SUPER_STAR, ITEM_GUNYA_GUMMI, ITEM_PUMP,
    ITEM_BIKURI_HAKO, ITEM_MAGNET, ITEM_TRIPLE_SHELL, ITEM_TRIPLE_BANANA,
    ITEM_TRIPLE_TARAI, ITEM_TRIPLE_ENMAKU, ITEM_TRIPLE_TERESA, ITEM_TRIPLE_PIE,
    ITEM_TRIPLE_GABYOU, ITEM_TRIPLE_KAKUKAKU_TIYA, ITEM_TRIPLE_HARISENBON, ITEM_TRIPLE_TATUMAKI,
    ITEM_TRIPLE_KURO_KOURA, ITEM_TRIPLE_RAKUGAKI_PEN, ITEM_WARAI_BUKURO, ITEM_JIGEN_BAKUDAN_BIG,
    ITEM_STAR, ITEM_HAMMER_M, ITEM_HAMMER_L, ITEM_BLOCK_M,
    ITEM_BLOCK_L, ITEM_SPECIAL_COIN_M, ITEM_SPECIAL_COIN_L, ITEM_FIRE_BALL_M,
    ITEM_FIRE_BALL_L, ITEM_WANWAN, ITEM_BIYOYON_PUNCH, ITEM_ONARA,
    ITEM_NINNIKU, ITEM_HANAKUSO_BAKUDAN, ITEM_BOM_HEI, ITEM_FRYING_PAN,
    ITEM_PAKKUN_FLOWER, ITEM_CAKE, ITEM_PRINCESS_BIRD, ITEM_HEART,
    ITEM_HONOO_NO_MOTO, ITEM_KILLER_2, ITEM_NIKU, ITEM_KUPPA_NO_KOURA,
    ITEM_DOSSUN, ITEM_KINOKO_HAMMER, ITEM_KINOKO_NO_KONA, ITEM_GENKI_KINOKO,
    ITEM_DOKU_KINOKO, ITEM_GENKAKU_KINOKO, ITEM_10T_HAMMER, ITEM_JUMBO_BANANA,
    ITEM_OISII_BANANA, ITEM_TARU, ITEM_CONGA, ITEM_HARISEN,
    ITEM_NAZO_NO_TAMAGO, ITEM_MELON, ITEM_GOROGOR_TAMAGO, ITEM_BERO,
    ITEM_PIKOPIKO_HAMMER, ITEM_PIKOPIKO_HAMMER_W, ITEM_RARRY_X, ITEM_FAIRY,
    ITEM_POOKA, ITEM_BOSS_GARAGA, ITEM_MONSTER_HAMMER, ITEM_BIKUURI_BALL,
    ITEM_MONSTER_ESA, ITEM_PETIT_MONSTER, ITEM_REIKONKA, ITEM_HIGE_MISSILE,
    ITEM_SPANNER, ITEM_NISE_MARIO_COIN, ITEM_EIYO_DRINK, ITEM_UNIBO,
    ITEM_MAME_BLOCK, ITEM_DODEKA_ENPITU, ITEM_BAGUBAGUTI, ITEM_MAME_DRINK,
    ITEM_TIBIKKO_GUSURI,
};
extern const UnlockRemap kItemUnlockRemap[3] = {
    {61, 0, 63},
    {50, 1, 51},
    {57, 2, 58},
};
SHARED_STATIC const UnlockGrant kItemUnlockGrants[120] = {
    {36, 60, 49, -1, -1},
    {95, 67, 53, -1, -1},
    {96, 67, 53, -1, -1},
    {96, 68, 53, -1, -1},
    {95, 68, 53, -1, -1},
    {2, 61, 50, -1, -1},
    {1, 61, 50, -1, -1},
    {1, 62, 50, -1, -1},
    {2, 62, 50, -1, -1},
    {68, 63, 51, -1, -1},
    {67, 63, 51, -1, -1},
    {67, 64, 51, -1, -1},
    {68, 64, 51, -1, -1},
    {38, 65, 52, -1, -1},
    {37, 65, 52, -1, -1},
    {37, 66, 52, -1, -1},
    {38, 66, 52, -1, -1},
    {77, 69, 54, -1, -1},
    {117, 73, 58, -1, -1},
    {11, 70, 55, -1, -1},
    {81, 71, 56, -1, -1},
    {13, 72, 57, -1, -1},
    {76, 74, 59, -1, -1},
    {120, 78, 63, -1, -1},
    {10, 75, 60, -1, -1},
    {86, 76, 61, -1, -1},
    {12, 77, 62, -1, -1},
    {66, 79, 64, -1, -1},
    {65, 83, 68, -1, -1},
    {18, 80, 65, -1, -1},
    {111, 81, 66, -1, -1},
    {20, 82, 67, -1, -1},
    {59, 84, 69, -1, -1},
    {71, 88, 73, -1, -1},
    {3, 85, 70, -1, -1},
    {88, 86, 71, -1, -1},
    {24, 87, 72, -1, -1},
    {72, 89, 74, -1, -1},
    {55, 93, 78, -1, -1},
    {6, 90, 75, -1, -1},
    {52, 91, 76, -1, -1},
    {19, 92, 77, -1, -1},
    {42, 94, 79, -1, -1},
    {56, 98, 83, -1, -1},
    {9, 95, 80, -1, -1},
    {119, 96, 81, -1, -1},
    {17, 97, 82, -1, -1},
    {122, 99, 84, -1, -1},
    {118, 104, 88, -1, -1},
    {4, 100, 85, -1, -1},
    {5, 100, 85, -1, -1},
    {5, 101, 85, -1, -1},
    {4, 101, 85, -1, -1},
    {97, 102, 86, -1, -1},
    {39, 103, 87, -1, -1},
    {107, 105, 89, -1, -1},
    {106, 109, 93, -1, -1},
    {7, 106, 90, -1, -1},
    {121, 107, 91, -1, -1},
    {15, 108, 92, -1, -1},
    {33, 110, 94, -1, -1},
    {136, 111, 95, -1, -1},
    {137, 112, 96, -1, -1},
    {138, 113, 97, -1, -1},
    {139, 114, 98, -1, -1},
    {140, 115, 99, -1, -1},
    {142, 116, 100, -1, -1},
    {143, 117, 101, -1, -1},
    {144, 118, 102, -1, -1},
    {145, 119, 103, -1, -1},
    {146, 120, 104, -1, -1},
    {63, 6, 0, -1, -1},
    {51, 8, 1, -1, -1},
    {58, 0, 2, -1, -1},
    {115, 14, 3, -1, -1},
    {113, 15, 4, -1, -1},
    {60, 16, 5, -1, -1},
    {44, 17, 6, -1, -1},
    {62, 18, 7, -1, -1},
    {34, 19, 8, -1, -1},
    {155, 20, 9, -1, -1},
    {29, 21, 10, -1, -1},
    {105, 22, 11, -1, -1},
    {64, 23, 12, -1, -1},
    {108, 24, 13, -1, -1},
    {82, 25, 14, -1, -1},
    {49, 26, 15, -1, -1},
    {150, 27, 16, -1, -1},
    {25, 28, 17, -1, -1},
    {48, 29, 18, -1, -1},
    {114, 30, 19, -1, -1},
    {109, 31, 20, -1, -1},
    {28, 32, 21, -1, -1},
    {89, 33, 22, -1, -1},
    {116, 34, 23, -1, -1},
    {110, 35, 24, -1, -1},
    {35, 36, 25, -1, -1},
    {85, 37, 26, -1, -1},
    {148, 38, 27, -1, -1},
    {147, 39, 28, -1, -1},
    {149, 40, 29, -1, -1},
    {153, 41, 30, -1, -1},
    {152, 42, 31, -1, -1},
    {157, 43, 32, -1, -1},
    {151, 44, 33, -1, -1},
    {154, 45, 34, -1, -1},
    {123, 46, 35, -1, -1},
    {124, 47, 36, -1, -1},
    {127, 48, 37, -1, -1},
    {128, 49, 38, -1, -1},
    {129, 50, 39, -1, -1},
    {126, 51, 40, -1, -1},
    {130, 52, 41, -1, -1},
    {131, 53, 42, -1, -1},
    {132, 54, 43, -1, -1},
    {134, 55, 44, -1, -1},
    {135, 56, 45, -1, -1},
    {133, 57, 46, -1, -1},
    {94, 58, 47, -1, -1},
    {47, 59, 48, -1, -1},
};
extern void PlayStats_OnAllItemsUnlocked_Stub(void);
static inline int ExcludePairsFlags(PlayerData *p, int n) {
    if (p->unlockFlags[0x3D] == 1 && p->unlockFlags[0x3E] == 1) n--;
    if (p->unlockFlags[0x3F] == 1 && p->unlockFlags[0x40] == 1) n--;
    if (p->unlockFlags[0x41] == 1 && p->unlockFlags[0x42] == 1) n--;
    if (p->unlockFlags[0x43] == 1 && p->unlockFlags[0x44] == 1) n--;
    if (p->unlockFlags[0x64] == 1 && p->unlockFlags[0x65] == 1) n--;
    return n;
}
static inline int CountUnlocked(PlayerData *p) {
    int n = 0, i;
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) if (p->unlockFlags[i] == 1) n++;
    return ExcludePairsFlags(p, n);
}
static inline int CheckRemap(PlayerData *p, const UnlockRemap *r, int id) {
    if (r->baseId == id && p->extraFlags[r->flagIdx] == 1) return r->resultId;
    return -1;
}
static inline int Resolve(PlayerData *p, int idx) {
    const UnlockRemap *remap;
    int id, i, r;
    if (idx < 0 || (unsigned int)idx >= PLAYERDATA_ITEM_COUNT) return 0;
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemap(p, remap, id);
        if (r >= 0) { id = r; break; }
    }
    return id;
}

/* The same lookup as Resolve above, for callers that pass the record as
 * bytes. */
static inline int CheckRemapBytes(unsigned char *self, const UnlockRemap *r, int id) {
    if (r->baseId == id && ((PlayerData *)self)->extraFlags[r->flagIdx] == 1) {
        return r->resultId;
    }
    return -1;
}




#include "game/PlayerDataProgressPrivate.h"
extern int g_pendingEnding;

#include "game/PlayerDataProgressPrivate.h"

#include "game/PlayerDataProgressPrivate.h"

#include "game/types/text_word.h"

#include "game/PlayerDataProgressPrivate.h"
#include "game/clGame.h"
#include "game/types/BackupData.h"
extern void PlayStats_IncAllCupsCleared3rdMilestone(void);
extern void PlayStats_IncAllCupsClearedFinalMilestone(void);

static inline int CompletionStage(void) {
    int stage = 0;
    int count = 0;
    int i;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 4) count++;
    }
    if (count == 8) stage = 1;
    count = 0;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 9) count++;
    }
    if (count == 8) stage = 2;
    return stage;
}
static inline unsigned char RankReached(PlayerData *p, int cc, int cup) {
    int rank;
    if (cc < CCCLASS_50 || cc > CCCLASS_150) return 0;
    if (cup < CUP_MR || cup >= CUP_COUNT) return 0;
    if (cup >= CUP_MR_CHALLENGE) cup -= CUP_MR_CHALLENGE; else cup -= CUP_MR;
    rank = p->cupRank[(unsigned int)cc][cup];
    if (rank >= 4) return 1;
    return 0;
}
static inline unsigned char AllCupsComplete(PlayerData *self, int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup != CUP_RB && RankReached(self, cc, cup) == 0) { all = 0; break; }
    }
    return all;
}

#include "game/PlayerDataProgressPrivate.h"
/* Same test as RankReached above without the unsigned index of the class
 * row; the two readers were compiled from different spellings. */
static inline unsigned char RankReachedSigned(PlayerData *p, int cc, int cup) {
    if (cc < CCCLASS_50 || cc > CCCLASS_150) return 0;
    if (cup < CUP_MR || cup >= CUP_COUNT) return 0;
    if (cup >= CUP_MR_CHALLENGE) cup -= CUP_MR_CHALLENGE; else cup -= CUP_MR;
    { int rank = p->cupRank[cc][cup];
    if (rank >= 4) return 1; }
    return 0;
}
static inline unsigned char AllCupsCompleteSigned(PlayerData *self, int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup != CUP_RB && RankReachedSigned(self, cc, cup) == 0) { all = 0; break; }
    }
    return all;
}

#include "game/types/UnlockRemap.h"

static inline int HeldRemap(unsigned char *self, const UnlockRemap *r, int id) {
    if (r->baseId == id && ((PlayerData *)self)->extraFlags[r->flagIdx] == 1) {
        return r->resultId;
    }
    return -1;
}

static inline int ResolveHeld(unsigned char *self, int idx) {
    int id;
    int i;
    int r;
    const UnlockRemap *remap;

    if (idx < 0 || (unsigned int)idx >= PLAYERDATA_ITEM_COUNT) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = HeldRemap(self, remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

extern int ItemAlias_DestToSource(int, signed char *);

#include "game/CoinMilestone.h"
/* The default player names (.data 0x8049B608); their strings come right
 * before PlayerData_Construct's pool slot. */
extern char lbl_806DA080[];
extern char lbl_806DA088[];
extern char lbl_806DA090[];
extern char lbl_806DA098[];
extern char lbl_806DA0A0[];
extern char lbl_806DA0A8[];
extern char lbl_806DA0B0[];
extern char lbl_806DA0B8[];
extern const char *g_defaultPlayerNames[13][2] = {
    lbl_806DA080,
    "ｍａｒｉｏ",
    lbl_806DA088,
    "ｌｕｉｇｉ",
    lbl_806DA090,
    "ｗａｒｉｏ",
    lbl_806DA098,
    "ｐｅａｃｈ",
    lbl_806DA0A0,
    "ｋｉｎｇ",
    "きのぴお",
    "ｔｏａｄ",
    "どんきー",
    lbl_806DA0A8,
    "よっしー",
    "ｙｏｓｈｉ",
    "ぱっくまん",
    lbl_806DA0B0,
    "みずまっく",
    "Ｍｓ．ｐ",
    "あかべい",
    lbl_806DA0B8,
    "わるいーじ",
    "ｗａｌｕ",
    "まめっち",
    "ｍａｍｅ"
};
#include "game/BootDispatcher.h"
extern char *strcpy(char *, const char *);
extern int rand(void);
extern const char *g_defaultPlayerNames[][2];
#include "game/CardReward.h"
#include "game/CoinMilage.h"
#include "game/Debug.h"

static inline int RollRareItem(void) {
    return (rand() % 20 == 0) ? 1 : 0;
}

static inline void GrantMilageItem(int character) {
    int item;
    CardReward_PickForCategory(character);
    item = CardReward_GetPicked();
    g_playerData.GrantItem(item, 1);
    DebugPrintf("GetMilageItem: %d - game/card2.cpp %d\n", item, 0x22B);
}


#include "game/types/PlayerData.h"
extern void *memset(void *, int, unsigned long);



/* ---- functions, in reverse address order (-inline deferred) ---- */
/* fakematch (trace, post-RA scheduler): natural code is a void function with three
 * direct g_allCupsComplete[n] = 0 stores. Returning the loop's base pointer adds a
 * `mr r3, base` to the last block; register allocation coalesces and deletes it,
 * which makes MWCC schedule that block again after allocation and gives the
 * target's epilogue order (lwz r31 / lwz r0 / lwz r30). regalloc_patterns 96.
 * 12-25 (lane 3): the natural void function with the three direct stores
 * matches when an unused intrinsic ends it (`int d = __cntlzw(0);`, the
 * "dead instruction" probe of docs/thread_tips.md), header changed to void
 * too. So the original had a statement there that leaves no code; which
 * one is not known, so the mark stays. */
unsigned char *PlayerData::Reset(unsigned char updateVolume) {
    int i;
    unsigned char *p;
    int j;
    for (i = 0; i < 6; i++) this->name[i] = 0;
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) this->unlockFlags[i] = 0;
    for (j = 0; j < PLAYERDATA_EXTRA_COUNT; j++) this->extraFlags[j] = 0;
    this->selected[0] = -1;
    this->selected[1] = -1;
    this->selected[2] = -1;
    this->country = isJapanese();
    this->playsLeft = PLAYERDATA_CARD_PLAYS;
    this->update = 0;
    this->volume = 2;
    memset(this, 0, 12);
    this->camera = 1;
    this->live = 1;
    this->variant = 0;
    this->kartVariant = 0;
    this->coinMilage = 0;
    this->lastClearCupClass = 0;
    this->lastClearCupUra = 0;
    this->cardState = CARDVER_CURRENT;
    this->streak = 0;
    this->unlockFlags[0] = 1;
    this->unlockFlags[1] = 1;
    this->unlockFlags[2] = 1;
    this->unlockFlags[3] = 1;
    this->unlockFlags[4] = 1;
    this->unlockFlags[5] = 1;
    this->unlockFlags[6] = 1;
    this->unlockFlags[7] = 1;
    this->unlockFlags[8] = 1;
    this->unlockFlags[9] = 1;
    this->unlockFlags[10] = 1;
    this->unlockFlags[11] = 1;
    this->unlockFlags[12] = 1;
    this->unlockFlags[13] = 1;
    this->lastGetItem = PLAYERDATA_NO_LAST_ITEM;
    this->title = 0;
    this->titleParam = 255;
    this->titleName = 0;
    this->volumeFlag = 0;
    if (updateVolume == 1) SetCardUse(this->volumeFlag);
    this->cupRank[0][0] = 0;
    this->cupRank[0][1] = 0;
    this->cupRank[0][2] = 0;
    this->cupRank[0][3] = 0;
    this->cupRank[0][4] = 0;
    this->cupRank[0][5] = 0;
    this->cupRank[0][6] = 0;
    this->cupRank[0][7] = 0;
    this->cupRank[1][0] = 0;
    this->cupRank[1][1] = 0;
    this->cupRank[1][2] = 0;
    this->cupRank[1][3] = 0;
    this->cupRank[1][4] = 0;
    this->cupRank[1][5] = 0;
    this->cupRank[1][6] = 0;
    this->cupRank[1][7] = 0;
    this->cupRank[2][0] = 0;
    this->cupRank[2][1] = 0;
    this->cupRank[2][2] = 0;
    this->cupRank[2][3] = 0;
    this->cupRank[2][4] = 0;
    this->cupRank[2][5] = 0;
    this->cupRank[2][6] = 0;
    this->cupRank[2][7] = 0;
    for (p = g_allCupsComplete, i = 0; i < 3; i++) p[i] = 0;
    this->playCount = 0;
    this->allItems = 0;
    this->special = 0;
    this->locTestCard = 0;
    return p;
}

/* The card-create pages' rows (clMiyoshiCardCreate's labels). count,
 * clears100, clears150: cups cleared per class (1 the normal rounds, 2 also
 * the URA rounds), 50cc first; every cleared round grants its reward item.
 * The 50cc parameter is reused as the loop's count (a local of its own gets
 * other registers). used: no plays left; gold: all three gold items, else
 * each by chance; locTest: a location test card (no plays, no rewards);
 * mileage: the coin mileage, granting its milestone items. */
void PlayerData::Construct(int character, int count, int clears100, int clears150,
    unsigned char used, unsigned char gold, unsigned char locTest,
    int wins, int mileage, unsigned char allItems) {
    strcpy((char *)this->name, g_defaultPlayerNames[character][isJapanese()]);
    this->wins = wins;
    this->coinMilage = mileage;
    this->special = locTest;
    if (used == 1) this->playsLeft = 0;
    if (locTest == 1) this->playsLeft = 0;
    if (this->special != 1) {
        int modes[3] = { count, clears100, clears150 };
        int cc;
        int pass;
        int cup;
        int round;
        int i;
        for (cc = CCCLASS_50; cc < CCCLASS_COUNT; cc++) {
            count = modes[cc];
            if (count > 0) {
                g_ccClass = cc;
                for (pass = 0; pass < count; pass++) {
                    for (cup = CUP_MR; cup < CUP_DN + 1; cup++) {
                        g_cupId = cup;
                        for (round = 0; round < 4; round++) {
                            int r = round;
                            if (pass == 1) r = round + 4;
                            g_roundIndex = r;
                            CardReward_RollRandomItem();
                            CardReward_Pick(cup, round);
                            GrantItem(CardReward_GetItem(), 1);
                        }
                        this->cupRank[cc][cup - CUP_MR] = pass == 0 ? (int)CUPRANK_CLEARED : (int)CUPRANK_URA_CLEARED;
                    }
                }
            }
        }
        if (allItems == 1) {
            for (i = 14; i <= 59; i++) this->unlockFlags[i] = 1;
            for (i = 3; i <= 48; i++) this->extraFlags[i] = 1;
        }
        if (gold == 1) {
            this->extraFlags[0] = 1;
            this->extraFlags[1] = 1;
            this->extraFlags[2] = 1;
        } else {
            this->extraFlags[0] = RollRareItem() != 0;
            this->extraFlags[1] = RollRareItem() != 0;
            this->extraFlags[2] = RollRareItem() != 0;
        }
        {
            int maximum;
            int coin;
            maximum = -1;
            for (coin = 0; coin < mileage; coin++) {
                int index = CoinMilestone_FindIndex(coin);
                if (index < 0) {
                    DebugPrintf("MilageMax!! - game/card2.cpp %d\n", 0x219);
                    return;
                }
                if (maximum < index) {
                    CoinMilestone *entry;
                    maximum = index;
                    entry = CoinMilestone_Get(index);
                    if (entry != 0 && entry->type == 1) {
                        GrantMilageItem(character);
                    }
                }
            }
        }
    }
}

unsigned char PlayerData_HasItem(unsigned char *self, int id, unsigned char aliases) {
    signed char idAlias = 0;
    int source = ItemAlias_DestToSource((unsigned char)id, &idAlias);
    int i;
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
        if (self[i + 0xA8] == 1) { /* unlockFlags[i]; the member form computes the address in another order */
            int item = ResolveHeld(self, i);
            unsigned char found = 0;
            if (aliases == 0) {
                if (id == item) found = 1;
            } else {
                signed char itemAlias = 0;
                int itemSource = ItemAlias_DestToSource((unsigned char)item, &itemAlias);
                if (itemSource == source) {
                    if (itemAlias == 1 && idAlias == 0) found = 1;
                    else if (itemAlias == 0 && idAlias == 0) found = 1;
                    else if (itemAlias == 1 && idAlias == 1) found = 1;
                }
                if (id == ITEM_GOLD_KOURA && itemSource == ITEM_MIDORI_KOURA) found = 1;
                if (id == ITEM_GOLD_TARAI && itemSource == ITEM_TARAI) found = 1;
                if (id == ITEM_GOLD_BANANA && itemSource == ITEM_BANANA) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}

void PlayerData::RefreshAllCupsComplete() {
    int cc;
    for (cc = CCCLASS_50; cc < CCCLASS_COUNT; cc++) {
        if (AllCupsCompleteSigned(this, cc) == 1) g_allCupsComplete[cc] = 1;
    }
}

void PlayerData::RecordRoundClear(int cup, int round, unsigned char update) {
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *this;
        int award = -1;
        int cc = g_ccClass;
        if (round <= 3) {
            if (this->cupRank[cc][cup] < round + 1) this->cupRank[cc][cup] = round + 1;
        } else {
            if (this->cupRank[cc][cup] < round + 2) this->cupRank[cc][cup] = round + 2;
        }
        if (old.cupRank[cc][cup] != this->cupRank[cc][cup]) {
            RoundResult *status = RoundResult_GetInstance();
            status->rankImproved = 1;
            if (cc == CCCLASS_100) award = 2;
            else if (cc == CCCLASS_150) award = 4;
            else award = 0;
            if ((signed char)g_backupData.region == 2 ||
                ((signed char)g_backupData.region == 1 && g_backupData.cardRw == 0)) {
                if (round == 3) {
                    if (CompletionStage() == 1) PlayStats_IncAllCupsCleared3rdMilestone();
                } else if (round == 7) {
                    award++;
                    if (CompletionStage() == 2) PlayStats_IncAllCupsClearedFinalMilestone();
                } else award = -1;
            } else if (cup + 1 == 6) {
                if (round == 3) PlayStats_IncAllCupsCleared3rdMilestone();
                else if (round == 7) {
                    PlayStats_IncAllCupsClearedFinalMilestone();
                    award++;
                } else award = -1;
            } else award = -1;
        }
        if (award >= 0) {
            g_pendingEnding = award;
            RoundResult_GetInstance()->ending = award;
        }
        if (AllCupsComplete(this, cc) == 1) g_allCupsComplete[cc] = 1;
        this->lastClearCupClass = cc;
        this->lastClearCupUra = round >= 4;
    }
}

void PlayerData::SetMissGp() {
    if (this->missGp == 0) {
        this->missGp = 1;
    }
}

void PlayerData::MarkCourseCompleted() {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= CCCLASS_50 || cc > CCCLASS_150) return;
    PlayerData *p = (PlayerData *)((unsigned char *)this + (cc - 1) * 32);
    p = (PlayerData *)((unsigned char *)p + index);
    unsigned char *flag = &p->completed[0][0][0];
    if (*flag == 0) {
        RoundResult *result = RoundResult_GetInstance();
        result->firstClear = 1;
        *flag = 1;
    }
}

void PlayerData::MarkCourseVisited() {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= CCCLASS_50 || cc > CCCLASS_150) return;
    PlayerData *p = (PlayerData *)((unsigned char *)this + (cc - 1) * 32);
    p = (PlayerData *)((unsigned char *)p + index);
    unsigned char *flag = &p->visited[0][0][0];
    if (*flag == 0) {
        *flag = 1;
    }
}

void PlayerData_RecordCupClear(PlayerData *self, int cup, int mode, unsigned char update) {
    int pending = g_pendingEnding;
    RoundResult *result = RoundResult_GetInstance();
    result->ending = pending;
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *self;
        int normalized = cup;
        int cc = g_ccClass;
        if (cup >= CUP_MR_CHALLENGE && cup <= CUP_DN_CHALLENGE) normalized = cup - 8;
        if (mode == 0) {
            if (CupRank(&old, cc, normalized) < CUPRANK_CLEARED) {
                RoundResult *p = RoundResult_GetInstance(); p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < CUPRANK_CLEARED) self->cupRank[cc][normalized - 1] = CUPRANK_CLEARED;
        } else {
            if (CupRank(&old, cc, normalized) < CUPRANK_URA_CLEARED) {
                RoundResult *p = RoundResult_GetInstance(); p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < CUPRANK_URA_CLEARED) self->cupRank[cc][normalized - 1] = CUPRANK_URA_CLEARED;
        }
    }
}

void PlayerData::GrantSpecialItems(unsigned char goldTarai, unsigned char goldKoura, unsigned char goldBanana, int unused) {
    if (goldTarai == 1) {
        GrantItem(ITEM_GOLD_TARAI, 1);
    }
    if (goldKoura == 1) {
        GrantItem(ITEM_GOLD_KOURA, 1);
    }
    if (goldBanana == 1) {
        GrantItem(ITEM_GOLD_BANANA, 1);
    }
    if (goldTarai == 1 || goldKoura == 1 || goldBanana == 1) {
        SoundMgr_Play(1);
        if (this->title == 0) {
            this->title = 0x72;
        }
    }
    this->volumeFlag = 1;
    SetCardUse(this->volumeFlag);
    if (unused == 0) {
        return;
    }
}

int PlayerData_ResolveUnlockedIdByIndex(unsigned char *self, int idx) {
    int id;
    int i;
    int r;
    const UnlockRemap *remap;

    if (idx < 0 || (unsigned int)idx >= PLAYERDATA_ITEM_COUNT) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemapBytes(self, remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

void PlayerData::GrantItem(int id, unsigned char select) {
    int before = CountUnlocked(this);
    int flagIdx;
    int i;
    for (i = 0; i < 120; i++) {
        const UnlockGrant *grant = &kItemUnlockGrants[i];
        if (id == grant->id) {
            flagIdx = grant->flagIdx;
            if (flagIdx >= 0) this->unlockFlags[flagIdx] = 1;
            flagIdx = grant->extraIdx;
            if (flagIdx >= 0) this->extraFlags[flagIdx] = 1;
        }
    }
    if (select == 1) {
        int after;
        for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
            if (id == Resolve(this, i)) { this->lastGetItem = i; break; }
        }
        after = CountUnlocked(this);
        if (before != after && after == ExcludePairsFlags(this, PLAYERDATA_ITEM_COUNT)) {
            this->allItems = 1;
            PlayStats_OnAllItemsUnlocked_Stub();
        }
    }
}

unsigned char PlayerData::HasExtraItem() {
    if (this->extraFlags[0] == 1 || this->extraFlags[1] == 1 || this->extraFlags[2] == 1) {
        return 1;
    }
    return 0;
}

int PlayerData::CountItems() {
    int n = 0;
    int i;
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
        if (this->unlockFlags[i] == 1) {
            n++;
        }
    }
    return ExcludePairs(this, n);
}

int PlayerData::GetItemTotal() {
    return ExcludePairs(this, PLAYERDATA_ITEM_COUNT);
}

void PlayerData::IncPlayCount() {
    if (this->playCount < 50) {
        this->playCount++;
    }
}

void PlayerData::SetVariant(int v) {
    if (v < 0 || v >= 13) {
        v = 0;
    }
    this->variant = v;
}

void SetKartVariantOnPlayer(PlayerData *p, int v) {
    if (v < 0 || v >= 4) {
        v = 0;
    }
    p->kartVariant = v;
}

void AddCoinMilage(PlayerData *p, int n) {
    p->coinMilage += n;
    if (p->coinMilage >= 99999) {
        p->coinMilage = 99999;
    }
}

int GetCoinMilage(PlayerData *p) {
    return p->coinMilage;
}

/* ---- card field tables ---- */
/* Several of the tables and strings below are read by nothing;
 * force_active keeps them, as the original link did. */
#pragma force_active on

/* .data 0x8049B608..0x8049BB30: the default player names and the card field
 * layout PlayerDataCard.cpp reads. The tags of 8 bytes or less live in .sdata2
 * just before PlayerDataCard's pool (autodata/sdata2_806DA080.c); the tables
 * may belong to one unit with PlayerDataCard.cpp, but PlayerData_AllCupsCleared3rd
 * between them is built with another compiler. */
extern char g_cardTagVersion[];
extern char g_cardTagCountry[];
extern char g_cardTagRemain[];
extern char g_cardTagUpdate[];
extern char g_cardTagName[];
extern char g_cardTagTitle[];
extern char g_cardTagVolume[];
extern char g_cardTagWins[];
extern char g_cardTagLose[];
extern char g_cardTagMissGp[];
#include "game/types/BitpackEntry.h"
BitpackEntry g_cardVersionBitFields[3] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { g_cardTagVersion, 3, 1, 0 },
};
BitpackEntry g_cardFieldLayout[73] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { g_cardTagVersion, 3, 1, 0 },
    { g_cardTagCountry, 1, 1, 0 },
    { "CAMERA-TAG", 1, 1, 0 },
    { g_cardTagRemain, 6, 1, 0 },
    { g_cardTagUpdate, 1, 1, 0 },
    { g_cardTagName, 8, 5, 0 },
    { "LAST_CHARA_TAG", 4, 1, 0 },
    { "LAST_KART_TAG", 1, 1, 0 },
    { g_cardTagTitle, 10, 1, 0 },
    { "TITLE-PARAM", 3, 1, 0 },
    { g_cardTagVolume, 3, 1, 0 },
    { g_cardTagWins, 10, 1, 0 },
    { g_cardTagLose, 10, 1, 0 },
    { "GET-ITEM-LIST", 1, 105, 0 },
    { "LAST-GET-ITEM", 7, 1, 0 },
    { "COIN_MILAGE_TAG", 17, 1, 0 },
    { "ITEMPACK-1", 7, 3, 0 },
    { "RESULT-GP-50-MR", 4, 1, 0 },
    { "RESULT-GP-50-DK", 4, 1, 0 },
    { "RESULT-GP-50-WC", 4, 1, 0 },
    { "RESULT-GP-50-PC", 4, 1, 0 },
    { "RESULT-GP-50-KP", 4, 1, 0 },
    { "RESULT-GP-50-RB", 4, 1, 0 },
    { "RESULT-GP-50-YI", 4, 1, 0 },
    { "RESULT-GP-50-DN", 4, 1, 0 },
    { "RESULT-GP-100-MR", 4, 1, 0 },
    { "RESULT-GP-100-DK", 4, 1, 0 },
    { "RESULT-GP-100-WC", 4, 1, 0 },
    { "RESULT-GP-100-PC", 4, 1, 0 },
    { "RESULT-GP-100-KP", 4, 1, 0 },
    { "RESULT-GP-100-RB", 4, 1, 0 },
    { "RESULT-GP-100-YI", 4, 1, 0 },
    { "RESULT-GP-100-DN", 4, 1, 0 },
    { "RESULT-GP-150-MR", 4, 1, 0 },
    { "RESULT-GP-150-DK", 4, 1, 0 },
    { "RESULT-GP-150-WC", 4, 1, 0 },
    { "RESULT-GP-150-PC", 4, 1, 0 },
    { "RESULT-GP-150-KP", 4, 1, 0 },
    { "RESULT-GP-150-RB", 4, 1, 0 },
    { "RESULT-GP-150-YI", 4, 1, 0 },
    { "RESULT-GP-150-DN", 4, 1, 0 },
    { "GHOST-MR", 1, 4, 0 },
    { "GHOST-DK", 1, 4, 0 },
    { "GHOST-WC", 1, 4, 0 },
    { "GHOST-PC", 1, 4, 0 },
    { "GHOST-KP", 1, 4, 0 },
    { "GHOST-RB", 1, 4, 0 },
    { "GHOST-YI", 1, 4, 0 },
    { "GHOST-DN", 1, 4, 0 },
    { "WIN-GHOST-MR", 1, 4, 0 },
    { "WIN-GHOST-DK", 1, 4, 0 },
    { "WIN-GHOST-WC", 1, 4, 0 },
    { "WIN-GHOST-PC", 1, 4, 0 },
    { "WIN-GHOST-KP", 1, 4, 0 },
    { "WIN-GHOST-RB", 1, 4, 0 },
    { "WIN-GHOST-YI", 1, 4, 0 },
    { "WIN-GHOST-DN", 1, 4, 0 },
    { g_cardTagMissGp, 1, 1, 0 },
    { "PLAYCOUNT-TAG", 6, 1, 0 },
    { "TA-RECORD-TA", 19, 1, 0 },
    { "TA-RECORD-STG", 3, 1, 0 },
    { "TA-RECORD-CRS", 1, 1, 0 },
    { "TA-RECORD-DIR", 1, 1, 0 },
    { "TITLE-PARAM2", 1, 1, 0 },
    { "TA-RECORD-CLASS", 2, 1, 0 },
    { "TA-RECORD-CHARA", 4, 1, 0 },
    { "TA-RECORD-KART", 2, 1, 0 },
    { "LAST-CLEAR-CUP-CLASS-TAG", 2, 1, 0 },
    { "LAST-CLEAR-CUP-URA-TAG", 1, 1, 0 },
    { "LIVE-TAG", 1, 1, 0 },
    { "RANKIN-TAG", 1, 5, 0 },
};
/* The rest of the unit's .rodata: tag tables nothing reads, then the format
 * strings of card2.cpp's pack, unpack and dump code, which the original
 * build compiled out. With -rostr the tag literals above land in .rodata in
 * the order the tables name them, before these objects. */
const char *const g_cardCourseTags[22] = {
    "RESULT-GP-MR",
    "RESULT-GP-DK",
    "RESULT-GP-WC",
    "RESULT-GP-PC",
    "RESULT-GP-KP",
    "RESULT-GP-RB",
    "GHOST-MR",
    "GHOST-DK",
    "GHOST-WC",
    "GHOST-PC",
    "GHOST-KP",
    "GHOST-RB",
    "GHOST-YI",
    "GHOST-DN",
    "WIN-GHOST-MR",
    "WIN-GHOST-DK",
    "WIN-GHOST-WC",
    "WIN-GHOST-PC",
    "WIN-GHOST-KP",
    "WIN-GHOST-RB",
    "WIN-GHOST-YI",
    "WIN-GHOST-DN"
};
extern const char g_cardItemPack2Tag[] = "ITEMPACK-2";
const char *const g_cardChallengeResultTags[6] = {
    "RESULT-CG-MR",
    "RESULT-CG-DK",
    "RESULT-CG-WC",
    "RESULT-CG-PC",
    "RESULT-CG-KP",
    "RESULT-CG-RB"
};
const char *const g_cardBattleResultTags[36] = {
    "BATTLE-WIN-MR-TAG",
    "BATTLE-LOSE-MR-TAG",
    "BATTLE-WIN-DK-TAG",
    "BATTLE-LOSE-DK-TAG",
    "BATTLE-WIN-WC-TAG",
    "BATTLE-LOSE-WC-TAG",
    "BATTLE-WIN-PC-TAG",
    "BATTLE-LOSE-PC-TAG",
    "BATTLE-WIN-KP-TAG",
    "BATTLE-LOSE-KP-TAG",
    "BATTLE-WIN-RB-TAG",
    "BATTLE-LOSE-RB-TAG",
    "RESULT-GP-50-MR",
    "RESULT-GP-50-DK",
    "RESULT-GP-50-WC",
    "RESULT-GP-50-PC",
    "RESULT-GP-50-KP",
    "RESULT-GP-50-RB",
    "RESULT-GP-50-YI",
    "RESULT-GP-50-DN",
    "RESULT-GP-100-MR",
    "RESULT-GP-100-DK",
    "RESULT-GP-100-WC",
    "RESULT-GP-100-PC",
    "RESULT-GP-100-KP",
    "RESULT-GP-100-RB",
    "RESULT-GP-100-YI",
    "RESULT-GP-100-DN",
    "RESULT-GP-150-MR",
    "RESULT-GP-150-DK",
    "RESULT-GP-150-WC",
    "RESULT-GP-150-PC",
    "RESULT-GP-150-KP",
    "RESULT-GP-150-RB",
    "RESULT-GP-150-YI",
    "RESULT-GP-150-DN"
};
extern const char lbl_8039E068[] = "bad name string\n";
extern const char lbl_8039E07C[] = "checksum calc %d backup %d\n";
extern const char lbl_8039E098[] = "check sum error\n";
extern const char lbl_8039E0AC[] = "app code ";
extern const char lbl_8039E0B8[] = "version %d\n";
extern const char lbl_8039E0C4[] = "******** card unpack **********\n";
extern const char lbl_8039E0E8[] = "memory null\n";
extern const char lbl_8039E0F8[] = "_gamecard.unpack is failed\n";
extern const char lbl_8039E114[] = "convertR2 is failed\n";
extern const char lbl_8039E12C[] = "convert!!\n";
extern const char lbl_8039E138[] = "no card data\n";
extern const char lbl_8039E148[] = "card memory %d(byte) %d(bit) remain %d(bit)\n";
extern const char lbl_8039E178[] = "******** card pack **********\n";
extern const char lbl_8039E198[] = "card memory %d(byte) %d(bit)\n";
extern const char lbl_8039E1B8[] = "over card memory %d\n";
extern const char lbl_8039E1D0[] = "name           : ";
extern const char lbl_8039E1E4[] = "volume         : %d\n";
extern const char lbl_8039E1FC[] = "wins           : %d\n";
extern const char lbl_8039E214[] = "lose           : %d\n";
extern const char lbl_8039E22C[] = "ta_record      : %d\n";
extern const char lbl_8039E244[] = "ta_recStg      : %d\n";
extern const char lbl_8039E25C[] = "ta_recCrs      : %d\n";
extern const char lbl_8039E274[] = "ta_recDir      : %d\n";
extern const char lbl_8039E28C[] = "ta_recClass    : %d\n";
extern const char lbl_8039E2A4[] = "ta_recChara    : %d\n";
extern const char lbl_8039E2BC[] = "ta_recKart     : %d\n";
extern const char lbl_8039E2D4[] = "play_count     : %d\n";
extern const char lbl_8039E2EC[] = "used           : %d\n";
extern const char lbl_8039E304[] = "update         : %d\n";
extern const char lbl_8039E31C[] = "miss_gp        : %d\n";
extern const char lbl_8039E334[] = "title_id       : %d\n";
extern const char lbl_8039E34C[] = "title_param    : %d\n";
extern const char lbl_8039E364[] = "title_name     : %d\n";
extern const char lbl_8039E37C[] = "chara          : %d\n";
extern const char lbl_8039E394[] = "kart           : %d\n";
extern const char lbl_8039E3AC[] = "camera_use     : %d\n";
extern const char lbl_8039E3C4[] = "in_flag        : %d\n";
extern const char lbl_8039E3DC[] = "location       : %d\n";
extern const char lbl_8039E3F4[] = "coin_milage    : %d\n";
extern const char lbl_8039E40C[] = "last_get_item  : %d\n";
extern const char lbl_8039E424[] = "itempack       : %d, %d, %d\n";
extern const char lbl_8039E444[] = "所持アイテム数 : %d\n";
extern const char lbl_8039E45C[] = "保存アイテム数 : %d\n";
extern const char lbl_8039E474[] = "results(stage%02d) : %d, %d, %d\n";
extern const char lbl_8039E498[] = "ghost[%d][%02d] - win : %d - %d\n";
#pragma force_active reset

}
