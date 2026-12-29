/* CardSaveData_Parser.cpp: the legacy card records. The parameter tables
 * (.rodata 0x80315378..), the record schemas and their field names, the two
 * decoders (v0 records through UnpackV1, v1 through CardSaveData_Parser),
 * the checksum check, the dispatcher, the item aliases and the defaults of a
 * fresh card. The decoders and the checksum keep C linkage. */
#include "game/GameIds.h"
#include "game/CardTrack.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/types/LegacyCardData.h"
#include "game/types/Bitpack.h"
#include "game/types/operator_new.h"
#include "game/CardSaveData_Parser.h"
#include "libc/string.h"
#include "game/types/BitpackEntry.h"
#include "game/BootDispatcher.h"
#include "game/TextRenderer_Draw.h"
#include "game/clGame.h"
#include "game/ItemAlias.h"
extern "C" {
/* Native shared card parameter tables (the field names are literals in CardSaveData_Parser.cpp). */
#include "game/types/shared_data.h"
#include "game/GameIds.h"
#include "game/speed_curves.h"
#include "game/item_pools.h"
SHARED_STATIC const int g_cardSlotItems[60] = {
    57, 43, 45, 93, 92, 91, 61, 78, 50, 70,
    74, 80, 115, 113, 114, 60, 62, 108, 109, 110,
    105, 64, 8, 46, 90, 89, 116, 85, 94, 27,
    29, 34, 35, 84, 44, 47, 277, 278, 279, 280,
    281, 282, 26, 25, 28, 82, 49, 48, 123, 127,
    129, 131, 132, 133, 134, 135, 124, 128, 126, 130
};
/* Ownership-dependent item aliases: an item, the item that has to be owned,
 * and what the first one then turns into. */
struct AliasRow { int source; int ownedIndex; int result; };
SHARED_STATIC const AliasRow g_ownedItemAliasRows[104] = {
    { 61, 0, 63 }, { 50, 1, 51 }, { 57, 2, 58 }, { 61, 3, 159 },
    { 62, 5, 162 }, { 78, 4, 161 }, { 108, 7, 166 }, { 50, 8, 160 },
    { 82, 9, 167 }, { 80, 10, 168 }, { 57, 11, 169 }, { 64, 12, 170 },
    { 43, 13, 172 }, { 93, 14, 173 }, { 92, 15, 174 }, { 91, 16, 175 },
    { 45, 17, 176 }, { 44, 18, 177 }, { 70, 19, 178 }, { 74, 20, 179 },
    { 8, 21, 180 }, { 113, 22, 181 }, { 114, 23, 182 }, { 105, 24, 183 },
    { 90, 25, 184 }, { 46, 26, 185 }, { 47, 27, 186 }, { 48, 28, 187 },
    { 49, 29, 188 }, { 116, 30, 189 }, { 89, 31, 194 }, { 84, 32, 190 },
    { 110, 33, 191 }, { 115, 34, 192 }, { 34, 35, 201 }, { 35, 36, 202 },
    { 26, 37, 196 }, { 28, 38, 197 }, { 27, 39, 198 }, { 25, 40, 199 },
    { 29, 41, 200 }, { 85, 42, 203 }, { 94, 43, 204 }, { 60, 44, 205 },
    { 109, 6, 163 }, { 36, 81, 206 }, { 95, 85, 207 }, { 96, 85, 208 },
    { 2, 82, 209 }, { 1, 82, 210 }, { 68, 83, 211 }, { 67, 83, 212 },
    { 38, 84, 213 }, { 37, 84, 214 }, { 77, 86, 215 }, { 21, 81, 216 },
    { 120, 85, 217 }, { 10, 82, 218 }, { 86, 83, 219 }, { 12, 84, 220 },
    { 66, 86, 221 }, { 31, 81, 222 }, { 65, 85, 223 }, { 18, 82, 224 },
    { 111, 83, 225 }, { 20, 84, 226 }, { 59, 86, 227 }, { 30, 81, 228 },
    { 117, 85, 229 }, { 11, 82, 230 }, { 81, 83, 231 }, { 13, 84, 232 },
    { 76, 86, 233 }, { 32, 81, 234 }, { 56, 85, 235 }, { 9, 82, 236 },
    { 119, 83, 237 }, { 17, 84, 238 }, { 122, 86, 239 }, { 22, 81, 240 },
    { 71, 85, 241 }, { 3, 82, 242 }, { 88, 83, 243 }, { 24, 84, 244 },
    { 72, 86, 245 }, { 16, 81, 246 }, { 55, 85, 247 }, { 6, 82, 248 },
    { 52, 83, 249 }, { 19, 84, 250 }, { 42, 86, 251 }, { 14, 81, 252 },
    { 118, 85, 253 }, { 4, 82, 254 }, { 5, 82, 255 }, { 97, 83, 256 },
    { 39, 84, 257 }, { 107, 86, 258 }, { 40, 81, 259 }, { 106, 85, 260 },
    { 7, 82, 261 }, { 121, 83, 262 }, { 15, 84, 263 }, { 33, 86, 264 },
};
SHARED_STATIC const int kVariantItems0[13] = {
    ITEM_STAR, /* CHARA_MARIO */
    ITEM_STAR, /* CHARA_LUIGI */
    ITEM_WARIO_CAR, /* CHARA_WARIO */
    ITEM_PRINCESS_DRINK, /* CHARA_PEACH */
    ITEM_SHELL_BODY, /* CHARA_BOWSER */
    ITEM_MIRACLE_KINOKO, /* CHARA_TOAD */
    ITEM_STAR_BANANA, /* CHARA_DK */
    ITEM_TAMAGO_BODY, /* CHARA_YOSHI */
    ITEM_POWER_ESA, /* CHARA_PACMAN */
    ITEM_POWER_ESA, /* CHARA_MSPACMAN */
    ITEM_MONSTER_SHIELD, /* CHARA_BLINKY */
    ITEM_STAR, /* CHARA_WALUIGI */
    ITEM_STAR, /* CHARA_MAMETCH */
};
SHARED_STATIC const int kVariantItems1[13] = {
    ITEM_HAMMER_M, /* CHARA_MARIO */
    ITEM_HAMMER_L, /* CHARA_LUIGI */
    ITEM_BIYOYON_PUNCH, /* CHARA_WARIO */
    ITEM_FRYING_PAN, /* CHARA_PEACH */
    ITEM_HONOO_NO_MOTO, /* CHARA_BOWSER */
    ITEM_KINOKO_HAMMER, /* CHARA_TOAD */
    ITEM_10T_HAMMER, /* CHARA_DK */
    ITEM_HARISEN, /* CHARA_YOSHI */
    ITEM_PIKOPIKO_HAMMER, /* CHARA_PACMAN */
    ITEM_PIKOPIKO_HAMMER_W, /* CHARA_MSPACMAN */
    ITEM_MONSTER_HAMMER, /* CHARA_BLINKY */
    ITEM_HAMMER_M, /* CHARA_WALUIGI */
    ITEM_HAMMER_M, /* CHARA_MAMETCH */
};
SHARED_STATIC const int kVariantItems2[13] = {
    ITEM_BLOCK_M, /* CHARA_MARIO */
    ITEM_BLOCK_L, /* CHARA_LUIGI */
    ITEM_ONARA, /* CHARA_WARIO */
    ITEM_PAKKUN_FLOWER, /* CHARA_PEACH */
    ITEM_KILLER_2, /* CHARA_BOWSER */
    ITEM_KINOKO_NO_KONA, /* CHARA_TOAD */
    ITEM_JUMBO_BANANA, /* CHARA_DK */
    ITEM_NAZO_NO_TAMAGO, /* CHARA_YOSHI */
    ITEM_RARRY_X, /* CHARA_PACMAN */
    ITEM_RARRY_X, /* CHARA_MSPACMAN */
    ITEM_BIKUURI_BALL, /* CHARA_BLINKY */
    ITEM_BLOCK_M, /* CHARA_WALUIGI */
    ITEM_BLOCK_M, /* CHARA_MAMETCH */
};
SHARED_STATIC const int kVariantItems3[13] = {
    ITEM_SPECIAL_COIN_M, /* CHARA_MARIO */
    ITEM_SPECIAL_COIN_L, /* CHARA_LUIGI */
    ITEM_NINNIKU, /* CHARA_WARIO */
    ITEM_CAKE, /* CHARA_PEACH */
    ITEM_NIKU, /* CHARA_BOWSER */
    ITEM_GENKI_KINOKO, /* CHARA_TOAD */
    ITEM_OISII_BANANA, /* CHARA_DK */
    ITEM_MELON, /* CHARA_YOSHI */
    ITEM_FAIRY, /* CHARA_PACMAN */
    ITEM_FAIRY, /* CHARA_MSPACMAN */
    ITEM_MONSTER_ESA, /* CHARA_BLINKY */
    ITEM_SPECIAL_COIN_M, /* CHARA_WALUIGI */
    ITEM_SPECIAL_COIN_M, /* CHARA_MAMETCH */
};
SHARED_STATIC const int kVariantItems4[13] = {
    ITEM_FIRE_BALL_M, /* CHARA_MARIO */
    ITEM_FIRE_BALL_L, /* CHARA_LUIGI */
    ITEM_HANAKUSO_BAKUDAN, /* CHARA_WARIO */
    ITEM_PRINCESS_BIRD, /* CHARA_PEACH */
    ITEM_KUPPA_NO_KOURA, /* CHARA_BOWSER */
    ITEM_DOKU_KINOKO, /* CHARA_TOAD */
    ITEM_TARU, /* CHARA_DK */
    ITEM_GOROGOR_TAMAGO, /* CHARA_YOSHI */
    ITEM_POOKA, /* CHARA_PACMAN */
    ITEM_POOKA, /* CHARA_MSPACMAN */
    ITEM_PETIT_MONSTER, /* CHARA_BLINKY */
    ITEM_FIRE_BALL_M, /* CHARA_WALUIGI */
    ITEM_FIRE_BALL_M, /* CHARA_MAMETCH */
};
SHARED_STATIC const int kVariantItems5[13] = {
    ITEM_WANWAN, /* CHARA_MARIO */
    ITEM_WANWAN, /* CHARA_LUIGI */
    ITEM_BOM_HEI, /* CHARA_WARIO */
    ITEM_HEART, /* CHARA_PEACH */
    ITEM_DOSSUN, /* CHARA_BOWSER */
    ITEM_GENKAKU_KINOKO, /* CHARA_TOAD */
    ITEM_CONGA, /* CHARA_DK */
    ITEM_BERO, /* CHARA_YOSHI */
    ITEM_BOSS_GARAGA, /* CHARA_PACMAN */
    ITEM_BOSS_GARAGA, /* CHARA_MSPACMAN */
    ITEM_REIKONKA, /* CHARA_BLINKY */
    ITEM_WANWAN, /* CHARA_WALUIGI */
    ITEM_WANWAN, /* CHARA_MAMETCH */
};
/* 203 unlock rules read by CardSaveData_Parser, then eight 12-byte
   character names in Shift-JIS that no code here reads. */
static const struct CardUnlockTable {
    CardUnlockRule rules[203];
    char names[8][12];
} sCardUnlockTable = {
    {
        { 36, 36, 49, 1, 0 },
        { 95, 40, 73, 5, 0 },
        { 96, 40, 73, 5, 0 },
        { 2, 37, 55, 2, 0 },
        { 1, 37, 55, 2, 0 },
        { 68, 38, 61, 3, 0 },
        { 67, 38, 61, 3, 0 },
        { 38, 39, 67, 4, 0 },
        { 37, 39, 67, 4, 0 },
        { 77, 41, 79, 6, 0 },
        { 30, 36, 49, 1, 0 },
        { 117, 40, 73, 5, 0 },
        { 11, 37, 55, 2, 0 },
        { 81, 38, 61, 3, 0 },
        { 13, 39, 67, 4, 0 },
        { 76, 41, 79, 6, 0 },
        { 21, 36, 49, 1, 0 },
        { 120, 40, 73, 5, 0 },
        { 10, 37, 55, 2, 0 },
        { 86, 38, 61, 3, 0 },
        { 12, 39, 67, 4, 0 },
        { 66, 41, 79, 6, 0 },
        { 31, 36, 49, 1, 0 },
        { 65, 40, 73, 5, 0 },
        { 18, 37, 55, 2, 0 },
        { 111, 38, 61, 3, 0 },
        { 20, 39, 67, 4, 0 },
        { 59, 41, 79, 6, 0 },
        { 22, 36, 49, 1, 0 },
        { 71, 40, 73, 5, 0 },
        { 3, 37, 55, 2, 0 },
        { 88, 38, 61, 3, 0 },
        { 24, 39, 67, 4, 0 },
        { 72, 41, 79, 6, 0 },
        { 16, 36, 49, 1, 0 },
        { 55, 40, 73, 5, 0 },
        { 6, 37, 55, 2, 0 },
        { 52, 38, 61, 3, 0 },
        { 19, 39, 67, 4, 0 },
        { 42, 41, 79, 6, 0 },
        { 32, 36, 49, 1, 0 },
        { 56, 40, 73, 5, 0 },
        { 9, 37, 55, 2, 0 },
        { 119, 38, 61, 3, 0 },
        { 17, 39, 67, 4, 0 },
        { 122, 41, 79, 6, 0 },
        { 14, 36, 49, 1, 0 },
        { 118, 40, 73, 5, 0 },
        { 4, 37, 55, 2, 0 },
        { 5, 37, 55, 2, 0 },
        { 97, 38, 61, 3, 0 },
        { 39, 39, 67, 4, 0 },
        { 107, 41, 79, 6, 0 },
        { 40, 36, 49, 1, 0 },
        { 106, 40, 73, 5, 0 },
        { 7, 37, 55, 2, 0 },
        { 121, 38, 61, 3, 0 },
        { 15, 39, 67, 4, 0 },
        { 33, 41, 79, 6, 0 },
        { 206, 36, 81, 1, 1 },
        { 207, 40, 85, 5, 1 },
        { 208, 40, 85, 5, 1 },
        { 209, 37, 82, 2, 1 },
        { 210, 37, 82, 2, 1 },
        { 211, 38, 83, 3, 1 },
        { 212, 38, 83, 3, 1 },
        { 213, 39, 84, 4, 1 },
        { 214, 39, 84, 4, 1 },
        { 215, 41, 86, 6, 1 },
        { 228, 36, 81, 1, 1 },
        { 229, 40, 85, 5, 1 },
        { 230, 37, 82, 2, 1 },
        { 231, 38, 83, 3, 1 },
        { 232, 39, 84, 4, 1 },
        { 233, 41, 86, 6, 1 },
        { 216, 36, 81, 1, 1 },
        { 217, 40, 85, 5, 1 },
        { 218, 37, 82, 2, 1 },
        { 219, 38, 83, 3, 1 },
        { 220, 39, 84, 4, 1 },
        { 221, 41, 86, 6, 1 },
        { 222, 36, 81, 1, 1 },
        { 223, 40, 85, 5, 1 },
        { 224, 37, 82, 2, 1 },
        { 225, 38, 83, 3, 1 },
        { 226, 39, 84, 4, 1 },
        { 227, 41, 86, 6, 1 },
        { 240, 36, 81, 1, 1 },
        { 241, 40, 85, 5, 1 },
        { 242, 37, 82, 2, 1 },
        { 243, 38, 83, 3, 1 },
        { 244, 39, 84, 4, 1 },
        { 245, 41, 86, 6, 1 },
        { 246, 36, 81, 1, 1 },
        { 247, 40, 85, 5, 1 },
        { 248, 37, 82, 2, 1 },
        { 249, 38, 83, 3, 1 },
        { 250, 39, 84, 4, 1 },
        { 251, 41, 86, 6, 1 },
        { 234, 36, 81, 1, 1 },
        { 235, 40, 85, 5, 1 },
        { 236, 37, 82, 2, 1 },
        { 237, 38, 83, 3, 1 },
        { 238, 39, 84, 4, 1 },
        { 239, 41, 86, 6, 1 },
        { 252, 36, 81, 1, 1 },
        { 253, 40, 85, 5, 1 },
        { 254, 37, 82, 2, 1 },
        { 255, 37, 82, 2, 1 },
        { 256, 38, 83, 3, 1 },
        { 257, 39, 84, 4, 1 },
        { 258, 41, 86, 6, 1 },
        { 259, 36, 81, 1, 1 },
        { 260, 40, 85, 5, 1 },
        { 261, 37, 82, 2, 1 },
        { 262, 38, 83, 3, 1 },
        { 263, 39, 84, 4, 1 },
        { 264, 41, 86, 6, 1 },
        { 63, 6, 0, -1, -1 },
        { 51, 8, 1, -1, -1 },
        { 58, 0, 2, -1, -1 },
        { 115, 12, 45, -1, -1 },
        { 113, 13, 46, -1, -1 },
        { 60, 15, 47, -1, -1 },
        { 44, 34, 48, -1, -1 },
        { 62, 16, 51, -1, -1 },
        { 34, 31, 52, -1, -1 },
        { 27, 29, 53, -1, -1 },
        { 29, 30, 54, -1, -1 },
        { 105, 20, 57, -1, -1 },
        { 64, 21, 58, -1, -1 },
        { 108, 17, 59, -1, -1 },
        { 82, 45, 60, -1, -1 },
        { 49, 46, 63, -1, -1 },
        { 26, 42, 64, -1, -1 },
        { 25, 43, 65, -1, -1 },
        { 90, 24, 66, -1, -1 },
        { 114, 14, 69, -1, -1 },
        { 84, 33, 70, -1, -1 },
        { 28, 44, 71, -1, -1 },
        { 116, 26, 75, -1, -1 },
        { 110, 19, 76, -1, -1 },
        { 35, 32, 77, -1, -1 },
        { 85, 27, 78, -1, -1 },
        { 89, 25, 72, -1, -1 },
        { 109, 18, 95, -1, -1 },
        { 47, 35, 96, -1, -1 },
        { 48, 47, 97, -1, -1 },
        { 159, 6, 3, -1, -1 },
        { 162, 16, 5, -1, -1 },
        { 161, 7, 4, -1, -1 },
        { 166, 17, 7, -1, -1 },
        { 160, 8, 8, -1, -1 },
        { 167, 45, 9, -1, -1 },
        { 168, 11, 10, -1, -1 },
        { 169, 0, 11, -1, -1 },
        { 170, 21, 12, -1, -1 },
        { 172, 1, 13, -1, -1 },
        { 173, 3, 14, -1, -1 },
        { 174, 4, 15, -1, -1 },
        { 175, 5, 16, -1, -1 },
        { 176, 2, 17, -1, -1 },
        { 177, 34, 18, -1, -1 },
        { 178, 9, 19, -1, -1 },
        { 179, 10, 20, -1, -1 },
        { 180, 22, 21, -1, -1 },
        { 181, 13, 22, -1, -1 },
        { 182, 14, 23, -1, -1 },
        { 183, 20, 24, -1, -1 },
        { 184, 24, 25, -1, -1 },
        { 185, 23, 26, -1, -1 },
        { 186, 35, 27, -1, -1 },
        { 187, 47, 28, -1, -1 },
        { 188, 46, 29, -1, -1 },
        { 189, 26, 30, -1, -1 },
        { 194, 25, 31, -1, -1 },
        { 190, 33, 32, -1, -1 },
        { 191, 19, 33, -1, -1 },
        { 192, 12, 34, -1, -1 },
        { 201, 31, 35, -1, -1 },
        { 202, 32, 36, -1, -1 },
        { 196, 42, 37, -1, -1 },
        { 197, 44, 38, -1, -1 },
        { 198, 29, 39, -1, -1 },
        { 199, 43, 40, -1, -1 },
        { 200, 30, 41, -1, -1 },
        { 203, 27, 42, -1, -1 },
        { 205, 15, 44, -1, -1 },
        { 163, 18, 6, -1, -1 },
        { 128, 57, 87, -1, -1 },
        { 129, 50, 88, -1, -1 },
        { 130, 59, 89, -1, -1 },
        { 131, 51, 90, -1, -1 },
        { 132, 52, 91, -1, -1 },
        { 133, 53, 92, -1, -1 },
        { 134, 54, 93, -1, -1 },
        { 135, 55, 94, -1, -1 },
        { 123, 48, 50, -1, -1 },
        { 127, 49, 56, -1, -1 },
        { 94, 28, 62, -1, -1 },
        { 124, 56, 68, -1, -1 },
        { 126, 58, 74, -1, -1 },
        { 204, 28, 43, -1, -1 },
    },
    {
        "きのぴお",
        "\x82\xc7\x82\xf1\x82\xab\x81\x5b", /* どんきー */
        "\x82\xe6\x82\xc1\x82\xb5\x81\x5b", /* よっしー */
        "ぱっくまん",
        "みずまっく",
        "あかべい",
        "\x82\xed\x82\xe9\x82\xa2\x81\x5b\x82\xb6", /* わるいーじ */
        "まめっち",
    },
};
#include "util/bitpack.h"

/* .data: the item list of each item variant (ResolveOwnedAlias reads them), and
 * the header schema of the packed card record. */
const int *g_variantItemTables[6] = {
    kVariantItems0, kVariantItems1,
    kVariantItems2, kVariantItems3,
    kVariantItems4, kVariantItems5,
};
struct BitpackEntry g_cardHeaderFields[3] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
};

/* The v0 and v1 record schemas. */
BitpackEntry g_cardFieldsV0[55] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
    { "LOCATION-TEST", 1, 1, 0 },
    { "COUNTRY", 1, 1, 0 },
    { "REMAIN", 6, 1, 0 },
    { "UPDATE", 1, 1, 0 },
    { "NAME", 8, 5, 0 },
    { "CHARA", 4, 1, 0 },
    { "TITLE", 8, 1, 0 },
    { "TITLE-PARAM", 3, 1, 0 },
    { "VOLUME", 3, 1, 0 },
    { "URA", 1, 1, 0 },
    { "WINS", 10, 1, 0 },
    { "LOSE", 10, 1, 0 },
    { "GET-ITEM-LIST", 1, 88, 0 },
    { "LAST-GET-ITEM", 8, 1, 0 },
    { "ITEMPACK-1", 7, 3, 0 },
    { "ITEMPACK-2", 7, 3, 0 },
    { "ITEMPACK-3", 7, 3, 0 },
    { "RESULT-GP-MR", 1, 4, 0 },
    { "RESULT-GP-DK", 1, 4, 0 },
    { "RESULT-GP-WC", 1, 4, 0 },
    { "RESULT-GP-PC", 1, 4, 0 },
    { "RESULT-GP-KP", 1, 4, 0 },
    { "RESULT-GP-RB", 1, 4, 0 },
    { "GHOST-MR", 1, 4, 0 },
    { "GHOST-DK", 1, 4, 0 },
    { "GHOST-WC", 1, 4, 0 },
    { "GHOST-PC", 1, 4, 0 },
    { "GHOST-KP", 1, 4, 0 },
    { "GHOST-RB", 1, 4, 0 },
    { "WIN-GHOST-MR", 1, 4, 0 },
    { "WIN-GHOST-DK", 1, 4, 0 },
    { "WIN-GHOST-WC", 1, 4, 0 },
    { "WIN-GHOST-PC", 1, 4, 0 },
    { "WIN-GHOST-KP", 1, 4, 0 },
    { "WIN-GHOST-RB", 1, 4, 0 },
    { "RECORD-TA", 19, 6, 0 },
    { "RECORD-STG", 3, 6, 0 },
    { "RECORD-CRS", 1, 6, 0 },
    { "RECORD-DIR", 1, 6, 0 },
    { "MISS-GP", 1, 1, 0 },
    { "BATTLE-WIN-MR-TAG", 6, 1, 0 },
    { "BATTLE-WIN-DK-TAG", 6, 1, 0 },
    { "BATTLE-WIN-WC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-PC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-KP-TAG", 6, 1, 0 },
    { "BATTLE-WIN-RB-TAG", 6, 1, 0 },
    { "BATTLE-LOSE-MR-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-DK-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-WC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-PC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-KP-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-RB-TAG", 1, 1, 0 },
};
BitpackEntry g_cardFieldsV1[64] = {
    { "APP-CODE", 8, 3, 0 },
    { "CHECKSUM", 8, 1, 0 },
    { "VERSION", 3, 1, 0 },
    { "COUNTRY", 1, 1, 0 },
    { "CAMERA-TAG", 1, 1, 0 },
    { "REMAIN", 6, 1, 0 },
    { "UPDATE", 1, 1, 0 },
    { "NAME", 8, 5, 0 },
    { "CHARA", 4, 1, 0 },
    { "TITLE", 8, 1, 0 },
    { "TITLE-PARAM", 3, 1, 0 },
    { "VOLUME", 3, 1, 0 },
    { "URA", 2, 1, 0 },
    { "WINS", 10, 1, 0 },
    { "LOSE", 10, 1, 0 },
    { "GET-ITEM-LIST", 1, 100, 0 },
    { "LAST-GET-ITEM", 8, 1, 0 },
    { "ITEMPACK-1", 8, 3, 0 },
    { "ITEMPACK-2", 8, 3, 0 },
    { "RESULT-GP-MR", 1, 4, 0 },
    { "RESULT-GP-DK", 1, 4, 0 },
    { "RESULT-GP-WC", 1, 4, 0 },
    { "RESULT-GP-PC", 1, 4, 0 },
    { "RESULT-GP-KP", 1, 4, 0 },
    { "RESULT-GP-RB", 1, 4, 0 },
    { "GHOST-MR", 1, 4, 0 },
    { "GHOST-DK", 1, 4, 0 },
    { "GHOST-WC", 1, 4, 0 },
    { "GHOST-PC", 1, 4, 0 },
    { "GHOST-KP", 1, 4, 0 },
    { "GHOST-RB", 1, 4, 0 },
    { "WIN-GHOST-MR", 1, 4, 0 },
    { "WIN-GHOST-DK", 1, 4, 0 },
    { "WIN-GHOST-WC", 1, 4, 0 },
    { "WIN-GHOST-PC", 1, 4, 0 },
    { "WIN-GHOST-KP", 1, 4, 0 },
    { "WIN-GHOST-RB", 1, 4, 0 },
    { "RECORD-TA", 19, 4, 0 },
    { "RECORD-STG", 3, 4, 0 },
    { "RECORD-CRS", 1, 4, 0 },
    { "RECORD-DIR", 1, 4, 0 },
    { "RECORD-CLASS", 1, 4, 0 },
    { "MISS-GP", 1, 1, 0 },
    { "BATTLE-WIN-MR-TAG", 6, 1, 0 },
    { "BATTLE-WIN-DK-TAG", 6, 1, 0 },
    { "BATTLE-WIN-WC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-PC-TAG", 6, 1, 0 },
    { "BATTLE-WIN-KP-TAG", 6, 1, 0 },
    { "BATTLE-WIN-RB-TAG", 6, 1, 0 },
    { "BATTLE-LOSE-MR-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-DK-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-WC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-PC-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-KP-TAG", 1, 1, 0 },
    { "BATTLE-LOSE-RB-TAG", 1, 1, 0 },
    { "PLAYCOUNT-TAG", 6, 1, 0 },
    { "PLAY-SUNDAYCOUNT-TAG", 6, 1, 0 },
    { "ITEMPACK-LAST-TAG", 1, 1, 0 },
    { "TA-RECORD-TA", 19, 1, 0 },
    { "TA-RECORD-STG", 3, 1, 0 },
    { "TA-RECORD-CRS", 1, 1, 0 },
    { "TA-RECORD-DIR", 1, 1, 0 },
    { "TITLE-PARAM2", 1, 1, 0 },
    { "TA-RECORD-CLASS", 1, 1, 0 },
};

/* The field-name lists the decoder walks. */
static const char *const kCupResultFields[6] = {
    "RESULT-GP-MR", "RESULT-GP-DK", "RESULT-GP-WC", "RESULT-GP-PC", "RESULT-GP-KP", "RESULT-GP-RB"
};
static const char *const kGhostFields[6] = {
    "GHOST-MR", "GHOST-DK", "GHOST-WC", "GHOST-PC", "GHOST-KP", "GHOST-RB"
};
static const char *const kWinGhostFields[6] = {
    "WIN-GHOST-MR", "WIN-GHOST-DK", "WIN-GHOST-WC", "WIN-GHOST-PC", "WIN-GHOST-KP", "WIN-GHOST-RB"
};
static const char *const kCupResultCgFields[6] = {
    "RESULT-CG-MR", "RESULT-CG-DK", "RESULT-CG-WC", "RESULT-CG-PC", "RESULT-CG-KP", "RESULT-CG-RB"
};
static const char *const kBattleTagFields[12] = {
    "BATTLE-WIN-MR-TAG", "BATTLE-LOSE-MR-TAG", "BATTLE-WIN-DK-TAG", "BATTLE-LOSE-DK-TAG",
    "BATTLE-WIN-WC-TAG", "BATTLE-LOSE-WC-TAG", "BATTLE-WIN-PC-TAG", "BATTLE-LOSE-PC-TAG",
    "BATTLE-WIN-KP-TAG", "BATTLE-LOSE-KP-TAG", "BATTLE-WIN-RB-TAG", "BATTLE-LOSE-RB-TAG"
};
static const char *const kItemPackFields[2] = { "ITEMPACK-1", "ITEMPACK-2" };
static const signed char kAppCode[3] = { 'M', 'K', 'A' };

}

extern "C" u8 CardSaveData_Parser(LegacyCardData *dest, void *pack, u8 publish);
extern "C" int Card_VerifyChecksum(void *unused, u8 *raw);

/* Resets the in-memory card record to a fresh card. */
void LegacyCardData::InitDefaults(unsigned char applyVolume) {
    for (int i = 0; i < 6; i++) {
        name[i] = 0;
    }
    for (int i = 0; i < 0x3C; i++) {
        items[i] = 0;
    }
    for (int j = 0; j < 0x64; j++) {
        getItemList[j] = 0;
    }
    language = isEnglishVersion();
    chara = -1;
    remain = PLAYERDATA_CARD_PLAYS;
    update = 0;
    volume = 2;
    memset(this, 0, 0xC);
    ura = 0;
    camera = 1;
    {
        unsigned char *item = items;
        for (int i = 0; i < 12; i++) {
            *item++ = 1;
        }
    }
    items[23] = 1;
    items[22] = 1;
    lastGetItem = 0xFF;
    title = 0;
    titleParam = 0xFF;
    cardUse = 0;
    if (applyVolume == 1) {
        SetCardUse(cardUse);
    }
    for (int cup = 0; cup < 6; cup++) {
        for (int slot = 0; slot < 4; slot++) {
            gpResult[cup][slot] = 0;
        }
    }
    for (int cup = 0; cup < 6; cup++) {
        for (int slot = 0; slot < 4; slot++) {
            gpRule[cup][slot] = 0;
        }
    }
    playSundayCount = 0;
    playCount = 0;
    playTotal = 0;
    unused184 = 0;
    uraReset = ura;
    unused198 = 0;
    unused17F = 0;
}

inline int LegacyCardData::OwnedAlias(const AliasRow* row, int item) {
    if (row->source == item && getItemList[row->ownedIndex] == 1) return row->result;
    return -1;
}

/* Whether one of the 60 owned items is `wanted`: the same id, or with
 * aliasMode the same item behind the aliases (an aliased copy counts for
 * the plain item, not the other way round); a golden shell, washtub or
 * banana counts as owned when the plain one is. */
unsigned char LegacyCardData::OwnsAnyAlias(int wanted, unsigned char aliasMode) {
    signed char wantedFlag = 0;
    int wantedSource = ItemAlias_DestToSource((unsigned char)wanted, &wantedFlag);
    for (int i = 0; i < 60; ++i) {
        if (items[i] == 1) {
            int resolved = ResolveOwnedAlias(i);
            unsigned char found = 0;
            if (aliasMode == 0) {
                if (wanted == resolved) found = 1;
            } else {
                signed char resolvedFlag = 0;
                int source = ItemAlias_DestToSource((unsigned char)resolved, &resolvedFlag);
                if (source == wantedSource) {
                    if (resolvedFlag == 1 && wantedFlag == 0) found = 1;
                    else if (resolvedFlag == 0 && wantedFlag == 0) found = 1;
                    else if (resolvedFlag == 1 && wantedFlag == 1) found = 1;
                }
                if (wanted == ITEM_GOLD_KOURA && source == ITEM_MIDORI_KOURA) found = 1;
                if (wanted == ITEM_GOLD_TARAI && source == ITEM_TARAI) found = 1;
                if (wanted == ITEM_GOLD_BANANA && source == ITEM_BANANA) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}

/* The item behind card slot `slot` (0-59): a per-character entry
 * (ITEM_COUNT to ITEM_COUNT + 5) becomes the last character's item from
 * g_variantItemTables, then the first alias row for it whose condition
 * item is in getItemList replaces it. */
int LegacyCardData::ResolveOwnedAlias(int slot) {
    if (slot < 0 || (unsigned int)slot >= 60) return 0;
    int item = g_cardSlotItems[slot];
    if (item >= ITEM_COUNT && item <= ITEM_COUNT + 5) {
        item -= ITEM_COUNT;
        item = g_variantItemTables[item][g_playerData.lastCharacter];
    }
    for (int i = 0; i < 104; ++i) {
        int alias = OwnedAlias(&g_ownedItemAliasRows[i], item);
        if (alias >= 0) { item = alias; break; }
    }
    return item;
}

/* ASSUMED: the card pack routine of this unit. Nothing calls it, so the linker
 * dropped it and kept only its messages, behind the dispatcher's in the
 * string pool. It is written after card_pack (card2.cpp), which packs
 * the current record; what it did with each field is not known. */
int LegacyCardData::Pack(u8 *out) {
    Bitpack pack;

    DebugPrintf("******** card pack **********\n");
    bitpack_init(&pack, g_cardFieldsV1, 0x40, out, 1);
    DebugPrintf("card memory %d(byte) %d(bit)\n", bitpack_get_used_bytes(&pack), bitpack_get_used_bits(&pack));
    if (bitpack_get_used_bytes(&pack) > CARD_TRACK_BYTES) {
        DebugPrintf("over card memory %d\n", bitpack_get_used_bytes(&pack));
        return 0;
    }
    if (chara >= CHARA_COUNT) {
        DebugPrintf("chara id error\n");
    }
    bitpack_write_field(&pack, chara, "CHARA", 0);
    return 1;
}

/* Reads a card image: the checksum gives the format version, and the fields
 * are read with that version's table (a version 0 card, from the location
 * test, sets locTestCard when published). With publish == 1 and a good read
 * the card becomes the one in use. 0 on a bad checksum, an unknown version or
 * too much data. */
u8 LegacyCardData::Unpack(const void *raw, u8 publish) {
    Bitpack *pack;
    u8 copy[CARD_TRACK_BYTES];

    DebugPrintf("******** card unpack **********\n");
    if (raw == 0) {
        DebugPrintf("memory null\n");
        return 0;
    }
    u8 result = 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    int version = Card_VerifyChecksum(this, copy);
    if (version < 0) return 0;
    memcpy(copy, raw, CARD_TRACK_BYTES);
    if (version >= 0) {
      if (version == CARDVER_LEGACY_0) {
        pack = new Bitpack(g_cardFieldsV0, 0x37, copy, 0);
        if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES)
            result = UnpackV1(pack, publish);
        remain = 0;
        if (publish == 1) g_playerData.locTestCard = 1;
      } else if (version == CARDVER_LEGACY_1) {
        pack = new Bitpack(g_cardFieldsV1, 0x40, copy, 0);
        if (bitpack_get_used_bytes(pack) <= CARD_TRACK_BYTES)
            result = CardSaveData_Parser(this, pack, publish);
      } else {
        DebugPrintf("no card data\n");
        return 0;
      }
    } else {
        DebugPrintf("no card data\n");
        return 0;
    }
    DebugPrintf("card memory %d(byte) %d(bit) remain %d(bit)\n", bitpack_get_used_bytes(pack),
                bitpack_get_used_bits(pack), 0x228 - bitpack_get_used_bits(pack));
    /* The original overflow path returns before releasing pack. */
    if (bitpack_get_used_bytes(pack) > CARD_TRACK_BYTES) return 0;
    delete pack;
    if (publish == 1 && result == 1) {
        cardUse = 1;
        g_cardHasUra = ura >= 1;
        SetCardUse(cardUse);
    }
    return result;
}

/* Packed card integrity check; the first argument is unused by this format. */
int Card_VerifyChecksum(void *unused, u8 *raw)
{
    Bitpack pack;
    unsigned int checksum;
    unsigned int signature;
    int j;
    bitpack_init(&pack, g_cardHeaderFields, 3, raw, 0);
    u8 *p = raw;
    checksum = 0;
    unsigned int sum = 0;
    bitpack_read_field_by_name(&pack, "CHECKSUM", &checksum, 0);
    bitpack_write_field(&pack, 0, "CHECKSUM", 0);
    for (int i = 0; i < CARD_TRACK_BYTES; i++) {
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
        bitpack_read_field_by_name(&pack, "APP-CODE", &signature, j);
        DebugPrintf("%c", signature);
        if (kAppCode[j] != signature) return -1;
    }
    DebugPrintf("\n");
    unsigned int version = -1;
    bitpack_read_field_by_name(&pack, "VERSION", &version, 0);
    DebugPrintf("version %d\n", version);
    return version;
}

/* A word of the card read as yes or no. It takes a long: a unsigned int parameter is
 * replaced by the caller's word, and then `progress` in the two result
 * inlines below gets another register. */
static bool CardFlag(long word) { return word != 0; }

/* UnpackV1 decodes a version-0 card (CARDVER_LEGACY_0, the
 * g_cardFieldsV0 schema; see the dispatcher above), whatever its name says. */
u8 LegacyCardData::UnpackV1(void *pack, u8 publish_character) {
    unsigned int locale = 0;
    unsigned int name_value;
    unsigned int value;
    u8 flag0 = 0;
    u8 flag1 = 0;
    u8 flag2 = 0;
    u16 *cursor;

    bitpack_read_field_by_name(pack, "COUNTRY", &locale, 0);
    if (locale != isEnglishVersion()) {
        return 0;
    }
    memset(this, 0, 12);
    int i = 0;
    cursor = name;
    for (; i < 5; i++, cursor++) {
        bitpack_read_field_by_name(pack, "NAME", &name_value, i);
        *cursor = CardChar_ToSjis((u8)name_value);
    }
    if (NameCheck_CardName(name) == 1) {
        DebugPrintf("bad name string\n");
        return 0;
    }

    bitpack_read_field_by_name(pack, "CHARA", &value, 0);
    chara = value;
    title = 0xFF;
    titleParam = 0;
    bitpack_read_field_by_name(pack, "VOLUME", &value, 0);
    volume = value;
    bitpack_read_field_by_name(pack, "WINS", &value, 0);
    wins = value;
    bitpack_read_field_by_name(pack, "LOSE", &value, 0);
    losses = value;
    bitpack_read_field_by_name(pack, "REMAIN", &value, 0);
    remain = value;
    bitpack_read_field_by_name(pack, "UPDATE", &value, 0);
    update = CardFlag(value);
    unsigned int flag_value = 0;
    for (int unlock_index = 0; unlock_index < 100; unlock_index++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &flag_value, unlock_index);
        if (flag_value == 1) {
            if (unlock_index == 0) flag0 = 1;
            if (unlock_index == 1) flag1 = 1;
            if (unlock_index == 2) flag2 = 1;
        }
    }
    if (publish_character == 1) {
        g_characterId = (CharacterId)chara;
    }
    if (!flag0) flag0 = 1;
    else if (!flag1) flag1 = 1;
    else if (!flag2) flag2 = 1;
    getItemList[0] = flag0;
    getItemList[1] = flag1;
    getItemList[2] = flag2;
    return 1;
}

/* Stores course i's time attack rank, wins, cleared and visited flags, and
 * class progress 2 with an award, else 0. */
void LegacyCardData::StoreRaceResult(int i,
    const unsigned int &rank, const unsigned int &wins, const unsigned int &cleared,
    const unsigned int &visited, const unsigned int &award) {
    unsigned int progress = 2;
    recordTa[i] = rank;
    recordStg[i] = wins;
    recordCrs[i] = CardFlag(cleared);
    recordDir[i] = CardFlag(visited);
    if (award == 0) progress = 0;
    recordClass[i] = progress;
}

void LegacyCardData::StoreTotalResult(const unsigned int &rank, const unsigned int &wins, const unsigned int &cleared,
    const unsigned int &visited, const unsigned int &award) {
    unsigned int progress = 2;
    taRecordTa = rank;
    taRecordStg = wins;
    taRecordCrs = CardFlag(cleared);
    taRecordDir = CardFlag(visited);
    if (award == 0) progress = 0;
    taRecordClass = progress;
}

/* Decodes a version-1 card (CARDVER_LEGACY_1, the g_cardFieldsV1 schema). */
u8 CardSaveData_Parser(LegacyCardData *dest, void *pack, u8 publish)
{
    unsigned int locale = 0, name, value;
    unsigned int cupRank;
    unsigned int rank, wins, cleared, visited, award;
    unsigned int grid, extra, unlock, counter, enabled, selection, selectedFlag;
    unsigned int mileage;
    unsigned int cupGroup;
    int nameIndex;
    const char *const *fields;
    int i;
    bitpack_read_field_by_name(pack, "COUNTRY", &locale, 0);
    if (locale != isEnglishVersion()) return 0;
    memset(dest, 0, 12);
    for (nameIndex = 0; nameIndex < 5; nameIndex++) {
        bitpack_read_field_by_name(pack, "NAME", &name, nameIndex);
        dest->name[nameIndex] = CardChar_ToSjis((u8)name);
    }
    if (NameCheck_CardName(dest->name) == 1) {
        DebugPrintf("bad name string\n");
        return 0;
    }
    bitpack_read_field_by_name(pack, "CHARA", &value, 0);
    dest->chara = value;
    bitpack_read_field_by_name(pack, "TITLE", &value, 0);
    dest->title = value;
    bitpack_read_field_by_name(pack, "TITLE-PARAM", &value, 0);
    dest->titleParam = value;
    bitpack_read_field_by_name(pack, "TITLE-PARAM2", &value, 0);
    dest->titleParam |= (value << 3) & 8;
    bitpack_read_field_by_name(pack, "VOLUME", &value, 0);
    dest->volume = value;
    bitpack_read_field_by_name(pack, "LAST-GET-ITEM", &value, 0);
    dest->lastGetItem = value;
    bitpack_read_field_by_name(pack, "URA", &value, 0);
    dest->ura = value;
    bitpack_read_field_by_name(pack, "WINS", &value, 0);
    dest->wins = value;
    bitpack_read_field_by_name(pack, "LOSE", &value, 0);
    dest->losses = value;
    bitpack_read_field_by_name(pack, "REMAIN", &value, 0);
    dest->remain = value;
    bitpack_read_field_by_name(pack, "UPDATE", &value, 0);
    dest->update = CardFlag(value);
    bitpack_read_field_by_name(pack, "CAMERA-TAG", &value, 0);
    dest->camera = CardFlag(value);
    for (cupGroup = 0; cupGroup < 6; cupGroup++) {
        for (int cupIndex = 0; cupIndex < 4; cupIndex++) {
            bitpack_read_field_by_name(pack, kCupResultFields[cupGroup], &cupRank, cupIndex);
            dest->gpResult[cupGroup][cupIndex] = cupRank;
        }
    }
    for (int i = 0; i < 4; i++) {
        bitpack_read_field_by_name(pack, "RECORD-TA", &rank, i);
        bitpack_read_field_by_name(pack, "RECORD-STG", &wins, i);
        bitpack_read_field_by_name(pack, "RECORD-CRS", &cleared, i);
        bitpack_read_field_by_name(pack, "RECORD-DIR", &visited, i);
        bitpack_read_field_by_name(pack, "RECORD-CLASS", &award, i);
        dest->StoreRaceResult(i, rank, wins, cleared, visited, award);
    }
    bitpack_read_field_by_name(pack, "TA-RECORD-TA", &rank, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-STG", &wins, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CRS", &cleared, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-DIR", &visited, 0);
    bitpack_read_field_by_name(pack, "TA-RECORD-CLASS", &award, 0);
    dest->StoreTotalResult(rank, wins, cleared, visited, award);
    {
        unsigned int group;
        int i;
        for (group = 0; group < 6; group++) {
            for (i = 0; i < 4; i++) {
                bitpack_read_field_by_name(pack, kWinGhostFields[group], &grid, i);
                dest->winGhost[group][i] = CardFlag(grid);
            }
        }
    }
    {
        unsigned int group;
        int i;
        for (group = 0; group < 6; group++) {
            extra = 0;
            for (i = 0; i < 4; i++) {
                bitpack_read_field_by_name(pack, kGhostFields[group], &extra, i);
                dest->ghost[group][i] = CardFlag(extra);
            }
        }
    }
    unlock = 0;
    {
    for (int unlockIndex = 0; unlockIndex < 100; unlockIndex++) {
        bitpack_read_field_by_name(pack, "GET-ITEM-LIST", &unlock, unlockIndex);
        dest->getItemList[unlockIndex] = CardFlag(unlock);
    }
    }
    const CardUnlockRule *rule = sCardUnlockTable.rules;
    for (i = 0; i < 203; i++, rule++) {
        if (rule->savedFlag >= 0 && dest->getItemList[rule->savedFlag] == 1 && rule->category >= 0)
            dest->items[rule->category] = 1;
        if (rule->group >= 0 && rule->savedFlag >= 0 && dest->getItemList[rule->savedFlag] == 1)
            dest->gpRule[rule->group - 1][rule->slot] = 1;
    }
    {
        unsigned int group;
        int i;
        for (group = 0; group < 2; group++) {
            counter = 0;
            for (i = 0; i < 3; i++) {
                bitpack_read_field_by_name(pack, kItemPackFields[group], &counter, i);
                dest->itemPack[group][i] = counter;
            }
        }
    }
    enabled = 0;
    bitpack_read_field_by_name(pack, "MISS-GP", &enabled, 0);
    dest->missGp = CardFlag(enabled);
    {
    unsigned int group;
    fields = kBattleTagFields;
    for (group = 0; group < 6; group++, fields += 2) {
        selection = 0;
        selectedFlag = 0;
        bitpack_read_field_by_name(pack, fields[0], &selection, 0);
        bitpack_read_field_by_name(pack, fields[1], &selectedFlag, 0);
        dest->battleWin[group] = selection;
        dest->battleLose[group] = CardFlag(selectedFlag);
    }
    }
    mileage = 0;
    bitpack_read_field_by_name(pack, "PLAYCOUNT-TAG", &mileage, 0);
    dest->playCount = mileage;
    bitpack_read_field_by_name(pack, "PLAY-SUNDAYCOUNT-TAG", &mileage, 0);
    dest->playSundayCount = mileage;
    dest->playTotal = dest->playSundayCount + dest->playCount;
    unsigned int total = 0;
    bitpack_read_field_by_name(pack, "ITEMPACK-LAST-TAG", &total, 0);
    dest->itemPackLast = total;
    if (publish == 1) g_characterId = (CharacterId)dest->chara;
    return 1;
}
