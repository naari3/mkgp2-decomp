/*
 * The player record file, 0x801D4118..0x801D7920: the original is a C++ file,
 * "game/card2.cpp" in its debug strings, built with -inline deferred,noauto, so its
 * functions are emitted last-defined first: the definitions below the data
 * stand in reverse address order (Reset first, PlayerData::FromLegacyCard
 * last). The data keeps its parse order: the item grant tables with the
 * unit's pool (.rodata 0x8039C718), the default player names, PlayerData::
 * Construct's {0,0,0} template, then the card field tables. The free
 * functions keep C linkage.
 * Until 12-28 this was four units (card2.cpp, PlayerData_IsUraUnlocked.cpp,
 * PlayerDataCard.cpp, PlayerData_FromLegacyCard.cpp, from the highest address
 * down). Why they are one file: one .sdata2 run, 0x806DA080..0x806DA120,
 * serves all of them and holds card2's eight default names before
 * PlayerDataCard's field tags, the reverse of their text order, which only
 * the reverse generation of one file gives; PlayerDataCard's code read
 * card2's .rodata strings by offset from one base, which is how MWCC
 * addresses the literals of its own file; extab and extabindex of the four
 * are one run; and joined they give the target with one compiler and one set
 * of flags (PlayerData_IsUraUnlocked needed GC/1.2.5n alone until its
 * parameter became const, fable thread 12-28). docs/open_work.md, "Card
 * units".
 */
#include "game/clsound/ClSound.h"
#include "game/GameIds.h"
#include "game/types/PlayerData.h"
#include "game/CupRankInline.h"

extern "C" {

static inline void CountPairOnce(PlayerData *p, int a, int b, int &n) {
    if (p->unlockFlags[a] == 1 && p->unlockFlags[b] == 1) {
        n--;
    }
}

/* Counts each item that has two unlock slots once when both are set: the
 * slots 0x3D/0x3E, 0x3F/0x40, 0x41/0x42, 0x43/0x44 and 0x64/0x65 hold the
 * M and L forms of the hammer, block, special coin, fire ball and the
 * plain and W pikopiko hammer (kItemBaseIdTable). */
static inline int ExcludePairs(PlayerData *p, int n) {
    CountPairOnce(p, 0x3D, 0x3E, n);
    CountPairOnce(p, 0x3F, 0x40, n);
    CountPairOnce(p, 0x41, 0x42, n);
    CountPairOnce(p, 0x43, 0x44, n);
    CountPairOnce(p, 0x64, 0x65, n);
    return n;
}

#include "game/PlayerData_GrantItemPrivate.h"
#include "game/types/shared_data.h"
/* Shared player-card constant pool, 0x8039C718..0x8039D8C0. */
extern const float cardPool[255] = {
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
#include "game/item_pools.h"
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
    { ITEM_MIDORI_KOURA, 0, ITEM_GOLD_KOURA },
    { ITEM_BANANA, 1, ITEM_GOLD_BANANA },
    { ITEM_TARAI, 2, ITEM_GOLD_TARAI },
};
SHARED_STATIC const UnlockGrant kItemUnlockGrants[120] = {
    { ITEM_STAR, 60, 49, -1, -1 },
    { ITEM_FIRE_BALL_M, 67, 53, -1, -1 },
    { ITEM_FIRE_BALL_L, 67, 53, -1, -1 },
    { ITEM_FIRE_BALL_L, 68, 53, -1, -1 },
    { ITEM_FIRE_BALL_M, 68, 53, -1, -1 },
    { ITEM_HAMMER_M, 61, 50, -1, -1 },
    { ITEM_HAMMER_L, 61, 50, -1, -1 },
    { ITEM_HAMMER_L, 62, 50, -1, -1 },
    { ITEM_HAMMER_M, 62, 50, -1, -1 },
    { ITEM_BLOCK_M, 63, 51, -1, -1 },
    { ITEM_BLOCK_L, 63, 51, -1, -1 },
    { ITEM_BLOCK_L, 64, 51, -1, -1 },
    { ITEM_BLOCK_M, 64, 51, -1, -1 },
    { ITEM_SPECIAL_COIN_M, 65, 52, -1, -1 },
    { ITEM_SPECIAL_COIN_L, 65, 52, -1, -1 },
    { ITEM_SPECIAL_COIN_L, 66, 52, -1, -1 },
    { ITEM_SPECIAL_COIN_M, 66, 52, -1, -1 },
    { ITEM_WANWAN, 69, 54, -1, -1 },
    { ITEM_HANAKUSO_BAKUDAN, 73, 58, -1, -1 },
    { ITEM_BIYOYON_PUNCH, 70, 55, -1, -1 },
    { ITEM_ONARA, 71, 56, -1, -1 },
    { ITEM_NINNIKU, 72, 57, -1, -1 },
    { ITEM_BOM_HEI, 74, 59, -1, -1 },
    { ITEM_PRINCESS_BIRD, 78, 63, -1, -1 },
    { ITEM_FRYING_PAN, 75, 60, -1, -1 },
    { ITEM_PAKKUN_FLOWER, 76, 61, -1, -1 },
    { ITEM_CAKE, 77, 62, -1, -1 },
    { ITEM_HEART, 79, 64, -1, -1 },
    { ITEM_KUPPA_NO_KOURA, 83, 68, -1, -1 },
    { ITEM_HONOO_NO_MOTO, 80, 65, -1, -1 },
    { ITEM_KILLER_2, 81, 66, -1, -1 },
    { ITEM_NIKU, 82, 67, -1, -1 },
    { ITEM_DOSSUN, 84, 69, -1, -1 },
    { ITEM_DOKU_KINOKO, 88, 73, -1, -1 },
    { ITEM_KINOKO_HAMMER, 85, 70, -1, -1 },
    { ITEM_KINOKO_NO_KONA, 86, 71, -1, -1 },
    { ITEM_GENKI_KINOKO, 87, 72, -1, -1 },
    { ITEM_GENKAKU_KINOKO, 89, 74, -1, -1 },
    { ITEM_TARU, 93, 78, -1, -1 },
    { ITEM_10T_HAMMER, 90, 75, -1, -1 },
    { ITEM_JUMBO_BANANA, 91, 76, -1, -1 },
    { ITEM_OISII_BANANA, 92, 77, -1, -1 },
    { ITEM_CONGA, 94, 79, -1, -1 },
    { ITEM_GOROGOR_TAMAGO, 98, 83, -1, -1 },
    { ITEM_HARISEN, 95, 80, -1, -1 },
    { ITEM_NAZO_NO_TAMAGO, 96, 81, -1, -1 },
    { ITEM_MELON, 97, 82, -1, -1 },
    { ITEM_BERO, 99, 84, -1, -1 },
    { ITEM_POOKA, 104, 88, -1, -1 },
    { ITEM_PIKOPIKO_HAMMER, 100, 85, -1, -1 },
    { ITEM_PIKOPIKO_HAMMER_W, 100, 85, -1, -1 },
    { ITEM_PIKOPIKO_HAMMER_W, 101, 85, -1, -1 },
    { ITEM_PIKOPIKO_HAMMER, 101, 85, -1, -1 },
    { ITEM_RARRY_X, 102, 86, -1, -1 },
    { ITEM_FAIRY, 103, 87, -1, -1 },
    { ITEM_BOSS_GARAGA, 105, 89, -1, -1 },
    { ITEM_PETIT_MONSTER, 109, 93, -1, -1 },
    { ITEM_MONSTER_HAMMER, 106, 90, -1, -1 },
    { ITEM_BIKUURI_BALL, 107, 91, -1, -1 },
    { ITEM_MONSTER_ESA, 108, 92, -1, -1 },
    { ITEM_REIKONKA, 110, 94, -1, -1 },
    { ITEM_HIGE_MISSILE, 111, 95, -1, -1 },
    { ITEM_SPANNER, 112, 96, -1, -1 },
    { ITEM_NISE_MARIO_COIN, 113, 97, -1, -1 },
    { ITEM_EIYO_DRINK, 114, 98, -1, -1 },
    { ITEM_UNIBO, 115, 99, -1, -1 },
    { ITEM_MAME_BLOCK, 116, 100, -1, -1 },
    { ITEM_DODEKA_ENPITU, 117, 101, -1, -1 },
    { ITEM_BAGUBAGUTI, 118, 102, -1, -1 },
    { ITEM_MAME_DRINK, 119, 103, -1, -1 },
    { ITEM_TIBIKKO_GUSURI, 120, 104, -1, -1 },
    { ITEM_GOLD_KOURA, 6, 0, -1, -1 },
    { ITEM_GOLD_BANANA, 8, 1, -1, -1 },
    { ITEM_GOLD_TARAI, 0, 2, -1, -1 },
    { ITEM_AMA_GUMO, 14, 3, -1, -1 },
    { ITEM_RAI_UN, 15, 4, -1, -1 },
    { ITEM_ONCHI_SPEAKER, 16, 5, -1, -1 },
    { ITEM_KLAXON, 17, 6, -1, -1 },
    { ITEM_BLACK_KOURA, 18, 7, -1, -1 },
    { ITEM_SHIELD, 19, 8, -1, -1 },
    { ITEM_BANANA_TRAIN, 20, 9, -1, -1 },
    { ITEM_HEAVY_KINOKO, 21, 10, -1, -1 },
    { ITEM_KANNSYAKU_DAMA, 22, 11, -1, -1 },
    { ITEM_ENRAKU, 23, 12, -1, -1 },
    { ITEM_BANANA_HOU_2, 24, 13, -1, -1 },
    { ITEM_HIGH_BEAM, 25, 14, -1, -1 },
    { ITEM_MEMAI_KIN, 26, 15, -1, -1 },
    { ITEM_NEZUMI_BAKUDAN, 27, 16, -1, -1 },
    { ITEM_KYODAIKA_KINOKO, 28, 17, -1, -1 },
    { ITEM_HANDLE_KIN, 29, 18, -1, -1 },
    { ITEM_YUKI_GUMO, 30, 19, -1, -1 },
    { ITEM_DOKU_BANANA_HOU_2, 31, 20, -1, -1 },
    { ITEM_TOUMEI_KINOKO, 32, 21, -1, -1 },
    { ITEM_JUMP_FUUIN_MISILE, 33, 22, -1, -1 },
    { ITEM_ITEM_FUUIN_MISILE, 34, 23, -1, -1 },
    { ITEM_KINOKO_HOU_2, 35, 24, -1, -1 },
    { ITEM_HANSYA_SHIELD, 36, 25, -1, -1 },
    { ITEM_RAKUGAKI_PEN, 37, 26, -1, -1 },
    { ITEM_OJAMA_FRAME, 38, 27, -1, -1 },
    { ITEM_KAMEN, 39, 28, -1, -1 },
    { ITEM_USA_MIMI, 40, 29, -1, -1 },
    { ITEM_SUPER_STAR, 41, 30, -1, -1 },
    { ITEM_GUNYA_GUMMI, 42, 31, -1, -1 },
    { ITEM_PUMP, 43, 32, -1, -1 },
    { ITEM_BIKURI_HAKO, 44, 33, -1, -1 },
    { ITEM_MAGNET, 45, 34, -1, -1 },
    { ITEM_TRIPLE_SHELL, 46, 35, -1, -1 },
    { ITEM_TRIPLE_BANANA, 47, 36, -1, -1 },
    { ITEM_TRIPLE_TARAI, 48, 37, -1, -1 },
    { ITEM_TRIPLE_ENMAKU, 49, 38, -1, -1 },
    { ITEM_TRIPLE_TERESA, 50, 39, -1, -1 },
    { ITEM_TRIPLE_PIE, 51, 40, -1, -1 },
    { ITEM_TRIPLE_GABYOU, 52, 41, -1, -1 },
    { ITEM_TRIPLE_KAKUKAKU_TIYA, 53, 42, -1, -1 },
    { ITEM_TRIPLE_HARISENBON, 54, 43, -1, -1 },
    { ITEM_TRIPLE_TATUMAKI, 55, 44, -1, -1 },
    { ITEM_TRIPLE_KURO_KOURA, 56, 45, -1, -1 },
    { ITEM_TRIPLE_RAKUGAKI_PEN, 57, 46, -1, -1 },
    { ITEM_WARAI_BUKURO, 58, 47, -1, -1 },
    { ITEM_JIGEN_BAKUDAN_BIG, 59, 48, -1, -1 },
};
#include "game/PlayStats.h"
inline int PlayerData::CountUnlocked() {
    int n = 0, i;
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
        if (unlockFlags[i] == 1) {
            n++;
        }
    }
    return ExcludePairs(this, n);
}
inline int PlayerData::CheckRemap(const UnlockRemap *r, int id) {
    if (r->baseId == id && extraFlags[r->flagIdx] == 1) {
        return r->resultId;
    }
    return -1;
}
inline int PlayerData::Resolve(int idx) {
    const UnlockRemap *remap;
    int id, i, r;
    if (idx < 0 || (unsigned int)idx >= PLAYERDATA_ITEM_COUNT) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemap(remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

#include "game/PlayerDataProgressPrivate.h"
#include "game/RoundResult.h"


#include "game/clGame.h"
#include "game/types/BackupData.h"

/* How far the current class (g_ccClass) is through all eight cup rows:
 * 1 once every row has its round 3 cleared (cupRank 4), 2 once every row
 * has round 7 cleared (cupRank 9), else 0. */
static inline int CompletionStage(void) {
    int stage = 0;
    int count = 0;
    int i;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 4) {
            count++;
        }
    }
    if (count == 8) {
        stage = 1;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 9) {
            count++;
        }
    }
    if (count == 8) {
        stage = 2;
    }
    return stage;
}
/* The cup's round 3, its last front round, is cleared (cupRank 4), as
 * PlayerData_HasReachedRound(p, cc, cup, 3). */
inline unsigned char PlayerData::RankReached(int cc, int cup) {
    int rank;
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    ToCupRankColumn(cup);
    rank = cupRank[(unsigned int)cc][cup];
    if (rank >= 4) {
        return 1;
    }
    return 0;
}
/* Every cup but CUP_RB has its round 3 cleared in class cc; the callers
 * then set g_allCupsComplete[cc]. */
inline unsigned char PlayerData::AllCupsComplete(int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup != CUP_RB && RankReached(cc, cup) == 0) {
            all = 0;
            break;
        }
    }
    return all;
}

/* Same test as RankReached above without the unsigned index of the class
 * row; the two readers were compiled from different spellings. */
inline unsigned char PlayerData::RankReachedSigned(int cc, int cup) {
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    ToCupRankColumn(cup);
    {
        int rank = cupRank[cc][cup];
        if (rank >= 4) {
            return 1;
        }
    }
    return 0;
}
inline unsigned char PlayerData::AllCupsCompleteSigned(int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup != CUP_RB && RankReachedSigned(cc, cup) == 0) {
            all = 0;
            break;
        }
    }
    return all;
}

#include "game/types/UnlockRemap.h"

/* defined further down; -inline deferred inlines it into PlayerData_HasItem */
int PlayerData_ResolveUnlockedIdByIndex(PlayerData *self, int idx);

#include "game/ItemAlias.h"

#include "game/CoinMilestone.h"
/* The default player names (.data 0x8049B608); their strings come right
 * before PlayerData::Construct's pool slot. */
extern const char *g_defaultPlayerNames[13][2] = {
    "まりお",
    "ｍａｒｉｏ",
    "るいじ",
    "ｌｕｉｇｉ",
    "わりお",
    "ｗａｒｉｏ",
    "ぴーち",
    "ｐｅａｃｈ",
    "くっぱ",
    "ｋｉｎｇ",
    "きのぴお",
    "ｔｏａｄ",
    "どんきー",
    "ｄｋ",
    "よっしー",
    "ｙｏｓｈｉ",
    "ぱっくまん",
    "ｐａｃ",
    "みずまっく",
    "Ｍｓ．ｐ",
    "あかべい",
    "ｒｅｄ",
    "わるいーじ",
    "ｗａｌｕ",
    "まめっち",
    "ｍａｍｅ"
};
#include "game/BootDispatcher.h"
/* C library functions: MSL's <string.h> and <stdlib.h> are not on the game
   units' include path. */
#include "libc/string.h"
#include "libc/stdlib.h"
extern const char *g_defaultPlayerNames[][2];
#include "game/CardReward.h"
#include "game/CoinMilage.h"
#include "game/Debug.h"

static inline int RollRareItem(void) {
    return (rand() % 20 == 0) ? 1 : 0;
}

#include "game/types/mem_fns.h"

/* ---- functions, in reverse address order (-inline deferred) ---- */
void PlayerData::Reset(unsigned char updateCardUse) {
    int i;
    int j;
    for (i = 0; i < 6; i++) {
        this->name[i] = 0;
    }
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
        this->unlockFlags[i] = 0;
    }
    for (j = 0; j < PLAYERDATA_EXTRA_COUNT; j++) {
        this->extraFlags[j] = 0;
    }
    this->selected[0] = -1;
    this->selected[1] = -1;
    this->selected[2] = -1;
    this->country = isEnglishVersion();
    this->playsLeft = PLAYERDATA_CARD_PLAYS;
    this->update = 0;
    this->volume = 2;
    memset(this, 0, 12);
    this->camera = 1;
    this->live = 1;
    this->lastCharacter = 0;
    this->lastKart = 0;
    this->coinMilage = 0;
    this->lastClearCupClass = 0;
    this->lastClearCupUra = 0;
    this->cardState = CARDVER_CURRENT;
    this->streak = 0;
    unsigned char *flag = this->unlockFlags;
    for (i = 0; i < 14; i++) {
        *flag++ = 1;
    }
    this->lastGetItem = PLAYERDATA_NO_LAST_ITEM;
    this->title = 0;
    this->titleParam = 255;
    this->titleName = 0;
    this->cardUse = 0;
    if (updateCardUse == 1) {
        SetCardUse(this->cardUse);
    }
    for (int cc = 0; cc < 3; cc++) {
        for (int cup = 0; cup < 8; cup++) {
            this->cupRank[cc][cup] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        g_allCupsComplete[i] = 0;
    }
    this->playCount = 0;
    this->allItems = 0;
    this->writeLocTest = 0;
    this->locTestCard = 0;
}

/* The card-create pages' rows (clMiyoshiCardCreate's labels). count,
 * clears100, clears150: cups cleared per class (1 the normal rounds, 2 also
 * the URA rounds), 50cc first; every cleared round grants its reward item.
 * The 50cc parameter is reused as the loop's count (a local of its own gets
 * other registers). used: no plays left; gold: all three gold items, else
 * each by chance; locTest: a location test card (no plays, no rewards);
 * mileage: the coin mileage, granting its milestone items. */
void PlayerData::Construct(int character, int count, int clears100, int clears150, unsigned char used,
                           unsigned char gold, unsigned char locTest, int wins, int mileage,
                           unsigned char allItems) {
    strcpy((char *)this->name, g_defaultPlayerNames[character][isEnglishVersion()]);
    this->wins = wins;
    this->coinMilage = mileage;
    this->writeLocTest = locTest;
    if (used == 1) {
        this->playsLeft = 0;
    }
    if (locTest == 1) {
        this->playsLeft = 0;
    }
    if (this->writeLocTest != 1) {
        int modes[3] = { count, clears100, clears150 };
        int cc;
        int pass;
        int cup;
        int round;
        int i;
        for (cc = CCCLASS_50; cc < CCCLASS_COUNT; cc++) {
            count = modes[cc];
            if (count > 0) {
                g_ccClass = (CcClass)cc;
                for (pass = 0; pass < count; pass++) {
                    for (cup = CUP_MR; cup < CUP_DN + 1; cup++) {
                        g_cupId = cup;
                        for (round = 0; round < 4; round++) {
                            int r = round;
                            if (pass == 1) {
                                r = round + 4;
                            }
                            g_roundIndex = r;
                            CardReward_RollRandomItem();
                            CardReward_Pick(cup, round);
                            GrantItem(CardReward_GetItem(), 1);
                        }
                        this->cupRank[cc][cup - CUP_MR] =
                            pass == 0 ? (int)CUPRANK_CLEARED : (int)CUPRANK_URA_CLEARED;
                    }
                }
            }
        }
        if (allItems == 1) {
            for (i = 14; i <= 59; i++) {
                this->unlockFlags[i] = 1;
            }
            for (i = 3; i <= 48; i++) {
                this->extraFlags[i] = 1;
            }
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
                    if (entry != 0 && entry->type == MILESTONE_ITEM) {
                        CardReward_PickForCharacter(character);
                        int item = CardReward_GetPicked();
                        g_playerData.GrantItem(item, 1);
                        DebugPrintf("GetMilageItem: %d - game/card2.cpp %d\n", item, 0x22B);
                    }
                }
            }
        }
    }
}

/* 1 when one of self's unlocked items is id. With aliases another form of
 * the same item counts too (ItemAlias_DestToSource), and the gold shell,
 * tub and banana count as owned with the plain one. */
unsigned char PlayerData_HasItem(PlayerData *self, int id, unsigned char aliases) {
    signed char idAlias = 0;
    int source = ItemAlias_DestToSource((unsigned char)id, &idAlias);
    int i;
    for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
        if (self->unlockFlags[i] == 1) {
            int item = PlayerData_ResolveUnlockedIdByIndex(self, i);
            unsigned char found = 0;
            if (aliases == 0) {
                if (id == item) {
                    found = 1;
                }
            } else {
                signed char itemAlias = 0;
                int itemSource = ItemAlias_DestToSource((unsigned char)item, &itemAlias);
                if (itemSource == source) {
                    if (itemAlias == 1 && idAlias == 0) {
                        found = 1;
                    } else if (itemAlias == 0 && idAlias == 0) {
                        found = 1;
                    } else if (itemAlias == 1 && idAlias == 1) {
                        found = 1;
                    }
                }
                if (id == ITEM_GOLD_KOURA && itemSource == ITEM_MIDORI_KOURA) {
                    found = 1;
                }
                if (id == ITEM_GOLD_TARAI && itemSource == ITEM_TARAI) {
                    found = 1;
                }
                if (id == ITEM_GOLD_BANANA && itemSource == ITEM_BANANA) {
                    found = 1;
                }
            }
            if (found == 1) {
                return 1;
            }
        }
    }
    return 0;
}

void PlayerData::RefreshAllCupsComplete() {
    int cc;
    for (cc = CCCLASS_50; cc < CCCLASS_COUNT; cc++) {
        if (AllCupsCompleteSigned(cc) == 1) {
            g_allCupsComplete[cc] = 1;
        }
    }
}

/* Records a clear of round (0-7, 4-7 the ura rounds) of cup (0-based) in
 * the current class: cupRank rises to round + 1, or round + 2 for an ura
 * round. When it rose, rankImproved is set and an ending may be chosen,
 * 0, 2 or 4 for 50, 100 or 150cc and one more after round 7: for round 3
 * or 7 of any cup in region 2 (or region 1 without the card reader, where
 * the all-cups milestones count only at their completion stage), and
 * elsewhere only for cup 5 (Rainbow). The ending goes to g_pendingEnding
 * and the round result. Also refreshes g_allCupsComplete and the last
 * cleared class and ura flag. Without update it only clears
 * g_pendingEnding. */
void PlayerData::RecordRoundClear(int cup, int round, unsigned char update) {
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *this;
        int award = -1;
        int cc = g_ccClass;
        if (round <= ROUND_INDEX_LAST_NORMAL) {
            if (this->cupRank[cc][cup] < round + 1) {
                this->cupRank[cc][cup] = round + 1;
            }
        } else {
            if (this->cupRank[cc][cup] < round + 2) {
                this->cupRank[cc][cup] = round + 2;
            }
        }
        if (old.cupRank[cc][cup] != this->cupRank[cc][cup]) {
            RoundResult *status = RoundResult_GetInstance();
            status->rankImproved = 1;
            if (cc == CCCLASS_100) {
                award = 2;
            } else if (cc == CCCLASS_150) {
                award = 4;
            } else {
                award = 0;
            }
            if (g_backupData.options.region == 2 ||
                (g_backupData.options.region == 1 && g_backupData.options.cardRw == 0)) {
                if (round == ROUND_INDEX_LAST_NORMAL) {
                    if (CompletionStage() == 1) {
                        PlayStats_IncAllCupsCleared3rdMilestone();
                    }
                } else if (round == ROUND_INDEX_LAST) {
                    award++;
                    if (CompletionStage() == 2) {
                        PlayStats_IncAllCupsClearedFinalMilestone();
                    }
                } else {
                    award = -1;
                }
            } else if (cup + 1 == 6) {
                if (round == ROUND_INDEX_LAST_NORMAL) {
                    PlayStats_IncAllCupsCleared3rdMilestone();
                } else if (round == ROUND_INDEX_LAST) {
                    PlayStats_IncAllCupsClearedFinalMilestone();
                    award++;
                } else {
                    award = -1;
                }
            } else {
                award = -1;
            }
        }
        if (award >= 0) {
            g_pendingEnding = award;
            RoundResult_GetInstance()->ending = award;
        }
        if (AllCupsComplete(cc) == 1) {
            g_allCupsComplete[cc] = 1;
        }
        this->lastClearCupClass = cc;
        this->lastClearCupUra = round >= 4;
    }
}

void PlayerData::SetMissGp() {
    if (this->missGp == 0) {
        this->missGp = 1;
    }
}

/* The course index runs over the whole [cup][reverse * 2 + long] table of the
 * class, so the cup is left at 0 below. Only 100cc and 150cc have a row
 * (row = cc - 1); a 50cc race marks nothing. MarkCourseVisited is the same. */
void PlayerData::MarkCourseCompleted() {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= CCCLASS_50 || cc > CCCLASS_150) {
        return;
    }
    int row = cc - 1;
    if (completed[row][0][index] == 0) {
        RoundResult *result = RoundResult_GetInstance();
        result->firstClear = 1;
        completed[row][0][index] = 1;
    }
}

void PlayerData::MarkCourseVisited() {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= CCCLASS_50 || cc > CCCLASS_150) {
        return;
    }
    int row = cc - 1;
    if (visited[row][0][index] == 0) {
        visited[row][0][index] = 1;
    }
}

/* Hands g_pendingEnding to the round result and clears it. With update,
 * raises cup's rank (a CupId; challenge ids count as their stage) in the
 * current class to CUPRANK_CLEARED, or CUPRANK_URA_CLEARED with ura (a
 * round past the fourth), and sets rankImproved when the rank was lower. */
void PlayerData_RecordCupClear(PlayerData *self, int cup, int ura, unsigned char update) {
    int pending = g_pendingEnding;
    RoundResult *result = RoundResult_GetInstance();
    result->ending = pending;
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *self;
        int normalized = cup;
        int cc = g_ccClass;
        if (cup >= CUP_MR_CHALLENGE && cup <= CUP_DN_CHALLENGE) {
            normalized = cup - 8;
        }
        if (ura == 0) {
            if (CupRank(&old, cc, normalized) < CUPRANK_CLEARED) {
                RoundResult *p = RoundResult_GetInstance();
                p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < CUPRANK_CLEARED) {
                self->cupRank[cc][normalized - 1] = CUPRANK_CLEARED;
            }
        } else {
            if (CupRank(&old, cc, normalized) < CUPRANK_URA_CLEARED) {
                RoundResult *p = RoundResult_GetInstance();
                p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < CUPRANK_URA_CLEARED) {
                self->cupRank[cc][normalized - 1] = CUPRANK_URA_CLEARED;
            }
        }
    }
}

/* Grants each gold item (tarai, shell, banana) whose flag is 1; if any was,
 * plays sound 1 and gives title 0x72 to a card without a title. Always
 * marks the card used. */
void PlayerData::GrantSpecialItems(unsigned char goldTarai, unsigned char goldKoura, unsigned char goldBanana,
                                   int unused) {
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
    this->cardUse = 1;
    SetCardUse(this->cardUse);
    if (unused == 0) {
        return;
    }
}

/* The ItemId that unlock slot idx stands for: its kItemBaseIdTable id, or
 * the first kItemUnlockRemap upgrade whose extra flag the card has; 0 for
 * a slot out of range. */
int PlayerData_ResolveUnlockedIdByIndex(PlayerData *self, int idx) {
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
        r = self->CheckRemap(remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

/* Sets the unlock and extra flags of every kItemUnlockGrants entry for id.
 * With select 1 it also becomes lastGetItem, and when the grant unlocked
 * the last missing item, allItems is set. */
void PlayerData::GrantItem(int id, unsigned char select) {
    int before = CountUnlocked();
    int flagIdx;
    int i;
    for (i = 0; i < 120; i++) {
        const UnlockGrant *grant = &kItemUnlockGrants[i];
        if (id == grant->id) {
            flagIdx = grant->flagIdx;
            if (flagIdx >= 0) {
                this->unlockFlags[flagIdx] = 1;
            }
            flagIdx = grant->extraIdx;
            if (flagIdx >= 0) {
                this->extraFlags[flagIdx] = 1;
            }
        }
    }
    if (select == 1) {
        int after;
        for (i = 0; i < PLAYERDATA_ITEM_COUNT; i++) {
            if (id == Resolve(i)) {
                this->lastGetItem = i;
                break;
            }
        }
        after = CountUnlocked();
        if (before != after && after == ExcludePairs(this, PLAYERDATA_ITEM_COUNT)) {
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

/* How many items the card has unlocked, an item with two slots (see
 * ExcludePairs) counted once when it has both. */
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

void PlayerData::SetLastCharacter(int character) {
    if (character < 0 || character >= 13) {
        character = 0;
    }
    this->lastCharacter = character;
}

void PlayerData_SetLastKart(PlayerData *p, int kart) {
    if (kart < 0 || kart >= 4) {
        kart = 0;
    }
    p->lastKart = kart;
}

void AddCoinMilage(PlayerData *p, int coins) {
    p->coinMilage += coins;
    if (p->coinMilage >= 99999) {
        p->coinMilage = 99999;
    }
}

int GetCoinMilage(PlayerData *p) {
    return p->coinMilage;
}

/* ---- card field tables ---- */
/* Several of the tables and strings below are read by nothing. */

/* The tag literals of nine bytes and more land in .rodata, the shorter ones in
 * .sdata2 (0x806DA080..0x806DA120). */
#include "game/types/BitpackEntry.h"
BitpackEntry g_cardVersionBitFields[3] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
};
BitpackEntry g_cardFieldLayout[73] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
    { "COUNTRY", 1, 1, 0 },
    { "CAMERA-TAG", 1, 1, 0 },
    { "REMAIN", 6, 1, 0 },
    { "UPDATE", 1, 1, 0 },
    { "NAME", 8, 5, 0 },
    { "LAST_CHARA_TAG", 4, 1, 0 },
    { "LAST_KART_TAG", 1, 1, 0 },
    { "TITLE", 10, 1, 0 },
    { "TITLE-PARAM", 3, 1, 0 },
    { "VOLUME", 3, 1, 0 },
    { "WINS", 10, 1, 0 },
    { "LOSE", 10, 1, 0 },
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
    { "MISS-GP", 1, 1, 0 },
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
static const char *const sCupResultTags[6] = {
    "RESULT-GP-MR",
    "RESULT-GP-DK",
    "RESULT-GP-WC",
    "RESULT-GP-PC",
    "RESULT-GP-KP",
    "RESULT-GP-RB",
};
static const char *const sGhostTags[8] = {
    "GHOST-MR",
    "GHOST-DK",
    "GHOST-WC",
    "GHOST-PC",
    "GHOST-KP",
    "GHOST-RB",
    "GHOST-YI",
    "GHOST-DN",
};
static const char *const sGhostWinTags[8] = {
    "WIN-GHOST-MR",
    "WIN-GHOST-DK",
    "WIN-GHOST-WC",
    "WIN-GHOST-PC",
    "WIN-GHOST-KP",
    "WIN-GHOST-RB",
    "WIN-GHOST-YI",
    "WIN-GHOST-DN",
};
static const char sItemPack2Tag[] = "ITEMPACK-2";
static const char *const sChallengeResultTags[6] = {
    "RESULT-CG-MR",
    "RESULT-CG-DK",
    "RESULT-CG-WC",
    "RESULT-CG-PC",
    "RESULT-CG-KP",
    "RESULT-CG-RB"
};
static const char *const sBattleResultTags[12] = {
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
};
static const char *const sCupRankTags[3][8] = {
    { "RESULT-GP-50-MR", "RESULT-GP-50-DK", "RESULT-GP-50-WC", "RESULT-GP-50-PC",
      "RESULT-GP-50-KP", "RESULT-GP-50-RB", "RESULT-GP-50-YI", "RESULT-GP-50-DN" },
    { "RESULT-GP-100-MR", "RESULT-GP-100-DK", "RESULT-GP-100-WC", "RESULT-GP-100-PC",
      "RESULT-GP-100-KP", "RESULT-GP-100-RB", "RESULT-GP-100-YI", "RESULT-GP-100-DN" },
    { "RESULT-GP-150-MR", "RESULT-GP-150-DK", "RESULT-GP-150-WC", "RESULT-GP-150-PC",
      "RESULT-GP-150-KP", "RESULT-GP-150-RB", "RESULT-GP-150-YI", "RESULT-GP-150-DN" },
};

}


/* ---- 0x801D5C88..0x801D5D68 (was PlayerData_IsUraUnlocked.cpp) ---- */
/* PlayerData_IsUraUnlocked (0x801D5C88..0x801D5D68): 1 when every cup of
 * one cc class has cupRank 4 or more, that is, its fourth round (round 3)
 * cleared, which opens the class's reverse (URA) rounds: FlowCardCheck then
 * counts the URA stars and shows RES_CARDINFO_URA_STAR, RoundResult passes
 * it on as the ura flag. */
#include "game/PlayerDataProgressPrivate.h"
#include "game/PlayerData_IsUraUnlocked.h"

bool PlayerData_IsUraUnlocked(const PlayerData *p, int cc) {
    int i;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (p->cupRank[cc][i] < 4) {
            return 0;
        }
    }
    return 1;
}

/* ---- 0x801D43C4..0x801D5C88 (was PlayerDataCard.cpp): card_unpack, the card
 * version check and PlayerData_LoadFromCard, card_pack, the dropped dump
 * function, and the cup rank and streak accessors ---- */
#include "game/types/PlayerData.h"
#include "game/PlayerDataCard.h"
#include "game/CardTrack.h"
#include "game/GameIds.h"


#include "game/TextRenderer_Draw.h"
extern "C" {
#include "game/Debug.h"
#include "game/types/mem_fns.h"
#include "game/CardSaveParserPrivate.h"
#include "game/BootDispatcher.h"
#include "game/ItemRes_LookupDatPathByKey.h"
class clRankLog;
#include "game/types/teSingleton.h"
#include "game/clGame.h"
}


inline unsigned char PlayerData::AllCupsCleared(int cc) {
    unsigned char ok = 1;
    for (int cup = CUP_MR; cup <= CUP_DN; cup++) {
        if (cup == CUP_RB) {
            continue;
        }
        if (!PlayerData_HasReachedRound(this, cc, cup, 3)) {
            ok = 0;
            break;
        }
    }
    return ok;
}

#include "game/types/size_t.h"
#include "game/types/Bitpack.h"
#include "game/types/LegacyCardData.h"
extern "C" {
#include "util/bitpack.h"
#include "game/PlayerData.h"
}

extern "C" {
int PlayerData_ReadCardVersion(void *self, unsigned char *raw);
unsigned char card_unpack(PlayerData *self, void *pack, unsigned char publish);
#include "game/CardSaveData_Parser.h"

#include "game/types/operator_new.h"
}
#include "game/types/operator_new.h"

/* The functions, written last first: with -inline deferred the compiler
 * emits them in reverse order, and inlines the ones defined further down
 * (PlayerData_HasReachedRound into its callers). IsCupCleared150 keeps the
 * test written out: as a call of it, registers differ (12 lines). */

extern "C" {
/* ura: the reverse (URA) side of the cup, rounds 4-7. */
unsigned char RoundCupIsCompleted(PlayerData *p, int cc, int cup, int ura) {
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    ToCupRankColumn(cup);
    if (p->cupRank[cc][cup] >= (ura == 0 ? CUPRANK_CLEARED : CUPRANK_URA_CLEARED)) {
        return 1;
    }
    return 0;
}
}

extern "C" {
unsigned char PlayerData_HasReachedRound(PlayerData *p, int cc, int cup, int round) {
    int need;
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    ToCupRankColumn(cup);
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (p->cupRank[cc][cup] >= need) {
        return 1;
    }
    return 0;
}

}

extern "C" {
unsigned char RoundIsUnlocked(PlayerData *p, int round) {
    return PlayerData_HasReachedRound(p, g_ccClass, g_cupId, round);
}

}

extern "C" {
unsigned char PlayerData_IsCurrentCupStageCleared(PlayerData *p) {
    return PlayerData_HasReachedRound(p, g_ccClass, g_cupId, g_roundIndex >= 4 ? 7 : 3);
}

}

extern "C" {

unsigned char PlayerData::IsCupCleared150(int cup, int ura) {
    int round = 7;
    int need;
    if (ura == 0) {
        round = 3;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    ToCupRankColumn(cup);
    need = (unsigned char)(round + 1);
    if (round >= 4) {
        need++;
    }
    if (this->cupRank[CCCLASS_150][cup] >= need) {
        return 1;
    }
    return 0;
}
}

extern "C" {

/* The cup's rank in class cc (a challenge CupId counts as its cup); 0 for
 * a class or cup out of range. */
int PlayerData::GetCupRank(int cc, int cup) {
    if (cc < CCCLASS_50 || cc > CCCLASS_150) {
        return 0;
    }
    if (cup < CUP_MR || cup >= CUP_COUNT) {
        return 0;
    }
    ToCupRankColumn(cup);
    return this->cupRank[cc][cup];
}
}

extern "C" {
void PlayerData::IncStreak() {
    if (++this->streak > 31) {
        this->streak = 31;
    }
}

}

extern "C" {

int PlayerData_GetStreak(PlayerData *p) {
    return p->streak;
}

/* ASSUMED: a function the linker dropped. Its format strings are the last of the
 * unit's .rodata, behind card_pack's, so it was generated after card_pack; the
 * labels name the fields. Its own name, the statements between the prints and
 * the values of "used", "in_flag" and the two item counts are guesses. */
void PlayerData_DebugPrint(PlayerData *self) {
    int i;
    int j;

    DebugPrintf("name           : ");
    for (i = 0; i < 6; i++) {
        DebugPrintf("%c", self->name[i]);
    }
    DebugPrintf("\n");
    DebugPrintf("volume         : %d\n", self->volume);
    DebugPrintf("wins           : %d\n", self->wins);
    DebugPrintf("lose           : %d\n", self->losses);
    DebugPrintf("ta_record      : %d\n", self->raceTime);
    DebugPrintf("ta_recStg      : %d\n", self->cup);
    DebugPrintf("ta_recCrs      : %d\n", self->longRound);
    DebugPrintf("ta_recDir      : %d\n", self->reverse);
    DebugPrintf("ta_recClass    : %d\n", self->ccClass);
    DebugPrintf("ta_recChara    : %d\n", self->character);
    DebugPrintf("ta_recKart     : %d\n", self->kart);
    DebugPrintf("play_count     : %d\n", self->playCount);
    DebugPrintf("used           : %d\n", self->cardUse);
    DebugPrintf("update         : %d\n", self->update);
    DebugPrintf("miss_gp        : %d\n", self->missGp);
    DebugPrintf("title_id       : %d\n", self->title);
    DebugPrintf("title_param    : %d\n", self->titleParam);
    DebugPrintf("title_name     : %d\n", self->titleName);
    DebugPrintf("chara          : %d\n", self->lastCharacter);
    DebugPrintf("kart           : %d\n", self->lastKart);
    DebugPrintf("camera_use     : %d\n", self->camera);
    DebugPrintf("in_flag        : %d\n", self->allItems);
    DebugPrintf("location       : %d\n", self->country);
    DebugPrintf("coin_milage    : %d\n", self->coinMilage);
    DebugPrintf("last_get_item  : %d\n", self->lastGetItem);
    DebugPrintf("itempack       : %d, %d, %d\n", self->selected[0], self->selected[1], self->selected[2]);
    DebugPrintf("所持アイテム数 : %d\n", self->CountItems());
    DebugPrintf("保存アイテム数 : %d\n", self->GetItemTotal());
    for (i = 0; i < 8; i++) {
        DebugPrintf("results(stage%02d) : %d, %d, %d\n", i, self->cupRank[0][i], self->cupRank[1][i], self->cupRank[2][i]);
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            DebugPrintf("ghost[%d][%02d] - win : %d - %d\n", i, j, self->completed[1][i][j], self->visited[1][i][j]);
        }
    }
}
}

/* card_pack: packs the player record into the 0x45-byte card image.
 * The flag tables are written masked to 2 bits ((x == 1) & 3), which is what
 * emits the target's extrwi 2,25. */
extern "C" int card_pack(PlayerData *self, unsigned char *out, int mode) {
    Bitpack pack;
    unsigned char buf[CARD_TRACK_BYTES];
    unsigned short title;
    unsigned char title2;
    int sum;
    unsigned char *p;
    int chara;

    DebugPrintf("******** card pack **********\n");
    if (out == 0) {
        return 0;
    }
    memset(buf, 0, CARD_TRACK_BYTES);
    bitpack_init(&pack, g_cardFieldLayout, 0x49, buf, 1);
    DebugPrintf("card memory %d(byte) %d(bit)\n", bitpack_get_used_bytes(&pack), bitpack_get_used_bits(&pack));
    if (bitpack_get_used_bytes(&pack) > CARD_TRACK_BYTES) {
        DebugPrintf("over card memory %d\n", bitpack_get_used_bytes(&pack));
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        bitpack_write_field(&pack, (unsigned char)wchar_to_card_char(&self->name[i]), "NAME", i);
    }
    bitpack_write_field(&pack, self->country, "COUNTRY", 0);
    bitpack_write_field(&pack, self->camera == 1 ? 1 : 0, "CAMERA-TAG", 0);
    bitpack_write_field(&pack, self->live == 1 ? 1 : 0, "LIVE-TAG", 0);
    bitpack_write_field(&pack, self->playsLeft, "REMAIN", 0);
    bitpack_write_field(&pack, self->update == 1 ? 1 : 0, "UPDATE", 0);
    chara = (unsigned char)self->lastCharacter;
    chara = (signed char)chara;
    if (chara >= CHARA_COUNT) {
        chara = 0;
    }
    bitpack_write_field(&pack, chara, "LAST_CHARA_TAG", 0);
    bitpack_write_field(&pack, self->lastKart & 1, "LAST_KART_TAG", 0);
    title = 0;
    title2 = 0;
    calc_title_params(teSingleton<clRankLog>::GetInstance(), &title, &title2, self->title, self->titleParam,
                      self->titleName);
    bitpack_write_field(&pack, title & 0x3FF, "TITLE", 0);
    bitpack_write_field(&pack, title2 & 7, "TITLE-PARAM", 0);
    bitpack_write_field(&pack, (title2 >> 3) & 1, "TITLE-PARAM2", 0);
    bitpack_write_field(&pack, self->volume, "VOLUME", 0);
    bitpack_write_field(&pack, self->wins, "WINS", 0);
    bitpack_write_field(&pack, self->losses, "LOSE", 0);
    for (int i = 0; i < PLAYERDATA_EXTRA_COUNT; i++) {
        bitpack_write_field(&pack, self->extraFlags[i] == 1 ? 1 : 0, "GET-ITEM-LIST", i);
    }
    bitpack_write_field(&pack, self->lastGetItem, "LAST-GET-ITEM", 0);
    bitpack_write_field(&pack, self->coinMilage, "COIN_MILAGE_TAG", 0);
    bitpack_write_field(&pack, self->streak, "RANKIN-TAG", 0);
    for (int i = 0; i < 3; i++) {
        bitpack_write_field(&pack, self->selected[i], "ITEMPACK-1", i);
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            bitpack_write_field(&pack, self->cupRank[i][j] & 0xF,
                                sCupRankTags[i][j], 0);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_write_field(&pack, (self->completed[1][i][j] == 1) & 3,
                                sGhostTags[i], j);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_write_field(&pack, (self->visited[1][i][j] == 1) & 3,
                                sGhostWinTags[i], j);
        }
    }
    bitpack_write_field(&pack, self->missGp, "MISS-GP", 0);
    bitpack_write_field(&pack, self->playCount, "PLAYCOUNT-TAG", 0);
    bitpack_write_field(&pack, self->raceTime, "TA-RECORD-TA", 0);
    bitpack_write_field(&pack, self->cup, "TA-RECORD-STG", 0);
    bitpack_write_field(&pack, self->longRound, "TA-RECORD-CRS", 0);
    bitpack_write_field(&pack, self->reverse == 1 ? 1 : 0, "TA-RECORD-DIR", 0);
    bitpack_write_field(&pack, self->ccClass, "TA-RECORD-CLASS", 0);
    bitpack_write_field(&pack, self->character, "TA-RECORD-CHARA", 0);
    bitpack_write_field(&pack, self->kart, "TA-RECORD-KART", 0);
    int count = 0;
    for (int cup = 1; cup < 8; cup++) {
        if (PlayerData_HasReachedRound(self, g_ccClass, cup, 0) == 1) {
            count++;
        }
    }
    if (count > 0) {
        bitpack_write_field(&pack, self->lastClearCupClass, "LAST-CLEAR-CUP-CLASS-TAG", 0);
        bitpack_write_field(&pack, self->lastClearCupUra != 0, "LAST-CLEAR-CUP-URA-TAG", 0);
    }
    for (int i = 0; i < 3; i++) {
        bitpack_write_field(&pack, "MKA"[i], "APP-CODE", i);
    }
    if (self->writeLocTest == 0) {
        bitpack_write_field(&pack, 2, "VERSION", 0);
    } else {
        bitpack_write_field(&pack, 0, "VERSION", 0);
    }
    self->writeLocTest = 0;
    bitpack_write_field(&pack, 0, "CHECKSUM", 0);
    sum = 0;
    p = buf;
    for (int i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, sum & 0xFF, "CHECKSUM", 0);
    memcpy(out, buf, CARD_TRACK_BYTES);
}

extern "C" unsigned char PlayerData_LoadFromCard(PlayerData *self, const void *raw, unsigned char publish) {
    unsigned char result;
    int version;
    Bitpack *pack;
    unsigned char copy[CARD_TRACK_BYTES];
    LegacyCardData legacy;
    DebugPrintf("******** card unpack **********\n");
    if (!raw) {
        DebugPrintf("memory null\n");
        return 0;
    }
    result = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    version = PlayerData_ReadCardVersion(self, copy);
    if (version < 0) return 0;
    self->cardState = version;
    pack = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    if (self->cardState >= 0) {
        if (self->cardState == CARDVER_CURRENT) {
            pack = new Bitpack(g_cardFieldLayout, 0x49, copy, 0);
            if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES) {
                result = card_unpack(self, pack, publish);
            }
        } else if (self->cardState == CARDVER_LEGACY_1 || self->cardState == CARDVER_LEGACY_0) {
            CardData_InitDefaults(&legacy, 1);
            result = card_unpack_legacy_dispatch(&legacy, raw, 0);
            if (result == 0) {
                DebugPrintf("_gamecard.unpack is failed\n");
            }
            if (result == 1) {
                result = self->FromLegacyCard(&legacy);
            }
            if (result == 0) {
                DebugPrintf("convertR2 is failed\n");
            }
            DebugPrintf("convert!!\n");
        } else {
            DebugPrintf("no card data\n");
            return 0;
        }
    } else {
        DebugPrintf("no card data\n");
        return 0;
    }
    if (pack) {
        DebugPrintf("card memory %d(byte) %d(bit) remain %d(bit)\n", bitpack_get_used_bytes(pack), bitpack_get_used_bits(pack),
                    0x228 - bitpack_get_used_bits(pack));
        if (bitpack_get_used_bytes(pack) > CARD_TRACK_BYTES) {
            return 0;
        }
        delete pack;
    }
    if (publish == 1 && result == 1) {
        self->cardUse = 1;
        g_cardHasUra = 1;
        SetCardUse(self->cardUse);
    }
    return result;
}

/* Returns the card's format version (PlayerCardVersion), or -1 when the
 * checksum (the byte sum of the CARD_TRACK_BYTES with the CHECKSUM field
 * zeroed) or the three APP-CODE bytes do not match. raw is left as it was;
 * self is not read. */
extern "C" int PlayerData_ReadCardVersion(void *self, unsigned char *raw) {
    Bitpack pack;
    unsigned int checksum;
    unsigned int value;
    int version;
    unsigned int sum;
    int j;
    int i;
    unsigned char *p;
    bitpack_init(&pack, g_cardVersionBitFields, 3, raw, 0);
    p = raw;
    checksum = 0;
    sum = 0;
    bitpack_read_field_by_name(&pack, "CHECKSUM", &checksum, 0);
    bitpack_write_field(&pack, 0, "CHECKSUM", 0);
    for (i = 0; i < CARD_TRACK_BYTES; i++) {
        sum += *p++;
    }
    bitpack_write_field(&pack, checksum, "CHECKSUM", 0);
    DebugPrintf("checksum calc %d backup %d\n", sum &= 0xFF, checksum);
    if (sum != checksum) {
        DebugPrintf("check sum error\n");
        return -1;
    }
    DebugPrintf("app code ");
    for (j = 0; j < 3; j++) {
        bitpack_read_field_by_name(&pack, "APP-CODE", &value, j);
        DebugPrintf("%c", value);
        if ((unsigned int)"MKA"[j] != value) {
            return -1;
        }
    }
    DebugPrintf("\n");
    version = -1;
    bitpack_read_field_by_name(&pack, "VERSION", (unsigned int *)&version, 0);
    DebugPrintf("version %d\n", version);
    return version;
}

/* card_unpack: restores the player record from an unpacked card bitpack.
 * Returns 0, leaving the record untouched, for a card of the other language
 * version (COUNTRY), and 0 after the reset for a name NameCheck_CardName
 * rejects; else 1. With publish 1 it also selects the card's last character
 * and kart and sets g_allCupsComplete for each finished class. */
extern "C" unsigned char card_unpack(PlayerData *self, void *pack, unsigned char publish) {
    unsigned int country;
    unsigned int ch;
    unsigned int value;
    unsigned int title;
    unsigned int titleParam;
    unsigned int titleParam2;
    unsigned int rank;
    unsigned int raceTime;
    unsigned int cup;
    unsigned int longRound;
    unsigned int reverse;
    unsigned int ccClass;
    unsigned int character;
    unsigned int kart;
    unsigned int flag;
    unsigned int getItem;
    unsigned int itemPack;
    unsigned int missGp;
    unsigned int playCount;
    unsigned int clear;

    country = 0;
    bitpack_read_field_by_name(pack, "COUNTRY", &country, 0);
    if (country != isEnglishVersion()) {
        return 0;
    }
    self->Reset(0);
    memset(self, 0, 12);
    for (int i = 0; i < 5; i++) {
        bitpack_read_field_by_name(pack, "NAME", &ch, i);
        self->name[i] = CardChar_ToGlyphCode((unsigned char)ch);
    }
    if (NameCheck_CardName(self->name) == 1) {
        DebugPrintf("bad name string\n");
        return 0;
    }
    bitpack_read_field_by_name(pack, "LAST_CHARA_TAG", &value, 0);
    self->lastCharacter = value;
    bitpack_read_field_by_name(pack, "LAST_KART_TAG", &value, 0);
    self->lastKart = value;
    bitpack_read_field_by_name(pack, "TITLE", &title, 0);
    bitpack_read_field_by_name(pack, "TITLE-PARAM", &titleParam, 0);
    bitpack_read_field_by_name(pack, "TITLE-PARAM2", &titleParam2, 0);
    unsigned char param = titleParam | ((titleParam2 & 1) << 3);
    TitleDecode(teSingleton<clRankLog>::GetInstance(), &self->title, &self->titleParam, &self->titleName, (unsigned short)title,
                param);
    bitpack_read_field_by_name(pack, "LAST-GET-ITEM", &value, 0);
    self->lastGetItem = value;
    bitpack_read_field_by_name(pack, "COIN_MILAGE_TAG", &value, 0);
    self->coinMilage = (unsigned short)value;
    bitpack_read_field_by_name(pack, "RANKIN-TAG", &value, 0);
    self->streak = value;
    bitpack_read_field_by_name(pack, "VOLUME", &value, 0);
    self->volume = value;
    bitpack_read_field_by_name(pack, "WINS", &value, 0);
    self->wins = value;
    bitpack_read_field_by_name(pack, "LOSE", &value, 0);
    self->losses = value;
    bitpack_read_field_by_name(pack, "REMAIN", &value, 0);
    self->playsLeft = value;
    bitpack_read_field_by_name(pack, "UPDATE", &value, 0);
    self->update = value != 0;
    bitpack_read_field_by_name(pack, "CAMERA-TAG", &value, 0);
    self->camera = value != 0;
    bitpack_read_field_by_name(pack, "LIVE-TAG", &value, 0);
    self->live = value != 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            bitpack_read_field_by_name(pack, sCupRankTags[i][j], &rank, 0);
            self->cupRank[i][j] = rank & 0xF;
        }
    }
    bitpack_read_field_by_name(pack, "TA-RECORD-TA", &raceTime, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-STG", &cup, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CRS", &longRound, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-DIR", &reverse, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CLASS", &ccClass, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CHARA", &character, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-KART", &kart, 0);
    self->raceTime = raceTime;
    self->cup = cup;
    self->longRound = longRound != 0;
    self->reverse = reverse != 0;
    self->ccClass = ccClass;
    self->character = character;
    self->kart = kart;
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_read_field_by_name(pack, sGhostTags[i], &flag, j);
            self->completed[1][i][j] = flag & 1;
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            bitpack_read_field_by_name(pack, sGhostWinTags[i], &flag, j);
            self->visited[1][i][j] = flag & 1;
        }
    }
    getItem = 0;
    for (int i = 0; i < PLAYERDATA_EXTRA_COUNT; i++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &getItem, i);
        self->extraFlags[i] = getItem != 0;
    }
    for (int i = 0; i < 0x78; i++) {
        const UnlockGrant *e = &kItemUnlockGrants[i];
        if (e->extraIdx >= 0 && self->extraFlags[e->extraIdx] == 1 && e->flagIdx >= 0) {
            self->unlockFlags[e->flagIdx] = 1;
        }
    }
    itemPack = 0;
    for (int i = 0; i < 3; i++) {
        bitpack_read_field_by_name(pack, "ITEMPACK-1", &itemPack, i);
        self->selected[i] = itemPack;
    }
    bitpack_read_field_by_name(pack, "MISS-GP", &missGp, 0);
    self->missGp = missGp != 0;
    bitpack_read_field_by_name(pack, "PLAYCOUNT-TAG", &playCount, 0);
    self->playCount = playCount;
    bitpack_read_field_by_name(pack, "LAST-CLEAR-CUP-CLASS-TAG", &clear, 0);
    self->lastClearCupClass = clear;
    bitpack_read_field_by_name(pack, "LAST-CLEAR-CUP-URA-TAG", &clear, 0);
    self->lastClearCupUra = clear != 0;
    if (publish == 1) {
        g_characterId = (CharacterId)self->lastCharacter;
        int variant = 2;
        if (self->lastKart == 0) {
            variant = 0;
        }
        SetKartVariant(variant);
        if (self->AllCupsCleared(CCCLASS_50) == 1) {
            g_allCupsComplete[CCCLASS_50] = 1;
        }
        if (self->AllCupsCleared(CCCLASS_100) == 1) {
            g_allCupsComplete[CCCLASS_100] = 1;
        }
        if (self->AllCupsCleared(CCCLASS_150) == 1) {
            g_allCupsComplete[CCCLASS_150] = 1;
        }
    }
    return 1;
}


/* ---- 0x801D4118..0x801D43C4 (was PlayerData_FromLegacyCard.cpp) ---- */
/* 0x801D4118..0x801D43C4: convert a version 0/1 card record (a Mario Kart
 * Arcade GP 1 card, which OldCardRewrite offers to rewrite) into PlayerData. */
#include "game/singleton.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
#include "game/CardSaveData_Parser.h"
#include "game/ItemAlias.h"
#include "game/types/teSingleton.h"
#include "game/RankLog.h"
class clRankLog;

/* Fills the record from an unpacked old card: its name, last character, the
 * items it owns (through their alias ids), the plays left and its update
 * flag. Cup progress comes from the old card's six cup rows: with ura 1 or
 * more the 50cc and 100cc cups count as cleared, with ura 3 the 150cc ones
 * too, and with ura 2 each 150cc row takes the count of its leading rounds
 * with a result (gpResult); below that 50cc and 100cc take that count
 * (CLEARED with gpRule set).
 * Row 5 is cleared again in every class, wins and losses start at 0 and
 * the title is set to 0x71. Returns 0 only for a null card. */
unsigned char PlayerData::FromLegacyCard(LegacyCardData *card) {
    if (card == 0) {
        return 0;
    }
    for (int i = 0; i < 6; i++) {
        this->name[i] = card->name[i];
    }
    this->lastCharacter = card->chara;
    for (int i = 0; i < 60; i++) {
        int item = Items_ResolveOwnedAlias(card, i);
        if (Items_PlayerOwnsAnyAlias(card, item, 1) == 1) {
            GrantItem(ItemAlias_DestToSource(item, 0), 0);
        }
    }
    int course;
    this->extraFlags[0x31] = this->unlockFlags[0x3C] = course = 0;
    if (card->ura >= 1) {
        for (int i = 0; i < 6; i++) {
            this->cupRank[0][i] = CUPRANK_CLEARED;
            this->cupRank[1][i] = CUPRANK_CLEARED;
        }
        if (card->ura >= 3) {
            for (int i = 0; i < 6; i++) {
                this->cupRank[2][i] = CUPRANK_CLEARED;
            }
        } else if (card->ura >= 2) {
            for (; course < 6; course++) {
                int progress;
                for (progress = 0; progress < 4; progress++) {
                    if (card->gpResult[course][progress] == 0) {
                        break;
                    }
                }
                this->cupRank[2][course] = progress;
            }
        }
    } else {
        for (; course < 6; course++) {
            int progress;
            for (progress = 0; progress < 4; progress++) {
                if (card->gpResult[course][progress] == 0) {
                    break;
                }
            }
            if (card->gpRule[course][0]) {
                progress = CUPRANK_CLEARED;
            }
            this->cupRank[1][course] = progress;
            this->cupRank[0][course] = progress;
        }
    }
    this->cupRank[0][5] = 0;
    this->cupRank[1][5] = 0;
    this->cupRank[2][5] = 0;
    this->wins = 0;
    this->losses = 0;
    int title = 0;
    int param = 0;
    int name = 0;
    teSingleton<clRankLog>::GetInstance()->GetTitleResult(&title, &param, &name);
    this->title = 0x71;
    this->titleName = name;
    this->playsLeft = card->remain;
    this->update = card->update;
    return 1;
}
