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

#endif
