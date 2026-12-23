#ifndef GAME_GAMEIDS_H
#define GAME_GAMEIDS_H

/* Ids the game keeps in plain ints (g_gameMode, g_ccClass, g_cupId, ...).
 * Variables stay int: only the values are named, so the code is the same.
 * Each name comes from a string or table in the game; see the comments. */

/* g_gameMode. PlayStats counts gp*, ta* and vs* plays by these values. */
enum GameMode {
    GAMEMODE_GP = 0,
    GAMEMODE_TA = 1,
    GAMEMODE_VS = 2
};

/* g_ccClass. The "50cc" / "100cc" / "150cc" tables are indexed by it. */
enum CcClass {
    CCCLASS_50 = 0,
    CCCLASS_100 = 1,
    CCCLASS_150 = 2
};

/* g_cupId. 1-8: the stages, named after the clMapEffect class each one
 * creates (mapeffect.cpp); 9-16: their challenge games, after the clCGame
 * class MiniGame_CreateByCourseid creates. "MARIO STAGE", "DK STAGE",
 * "WARIO STAGE", "PAC-MAN STAGE", "BOWSER STAGE" and "RAINBOW STAGE" are
 * the menu names of 1-6. */
enum CupId {
    CUP_MR = 1,
    CUP_DK = 2,
    CUP_WC = 3,
    CUP_PC = 4,
    CUP_KP = 5,
    CUP_RB = 6,
    CUP_YI = 7,
    CUP_DN = 8,
    CUP_MR_CHALLENGE = 9,
    CUP_DK_CHALLENGE = 10,
    CUP_WC_CHALLENGE = 11,
    CUP_PC_CHALLENGE = 12,
    CUP_KP_CHALLENGE = 13,
    CUP_RB_CHALLENGE = 14,
    CUP_YI_CHALLENGE = 15,
    CUP_DN_CHALLENGE = 16
};

/* Character ids (g_characterId, KartDriver::chara, ...), in the order of the
 * card-create debug page's name table ("MARIO" .. "MAMETCH") and of the
 * driver model names (mario, luigi, wario, peach, koopa, kinopio, donkey,
 * yoshi, pacman, mspacman, monster, waluigi, mametch). */
enum CharacterId {
    CHARA_MARIO = 0,
    CHARA_LUIGI = 1,
    CHARA_WARIO = 2,
    CHARA_PEACH = 3,
    CHARA_BOWSER = 4,
    CHARA_TOAD = 5,
    CHARA_DK = 6,
    CHARA_YOSHI = 7,
    CHARA_PACMAN = 8,
    CHARA_MSPACMAN = 9,
    CHARA_BLINKY = 10,
    CHARA_WALUIGI = 11,
    CHARA_MAMETCH = 12
};

#endif
