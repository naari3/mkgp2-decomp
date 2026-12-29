#ifndef GAME_KART_CLASS_TABLES_H
#define GAME_KART_CLASS_TABLES_H

/* Three tables per character that clFlowChara.cpp and clFlowKart.cpp both
 * carry behind their sSpeedCurves: static consts of a shared header. */

/* The coin mileage at which the character's enhanced kart reaches its first
 * level, and its second. */
static const int sKartFirstLevelMileage[13] = {
    30,    /* CHARA_MARIO */
    1470,  /* CHARA_LUIGI */
    1230,  /* CHARA_WARIO */
    150,   /* CHARA_PEACH */
    750,   /* CHARA_BOWSER */
    1350,  /* CHARA_TOAD */
    270,   /* CHARA_DK */
    630,   /* CHARA_YOSHI */
    990,   /* CHARA_PACMAN */
    390,   /* CHARA_MSPACMAN */
    1110,  /* CHARA_BLINKY */
    510,   /* CHARA_WALUIGI */
    870,   /* CHARA_MAMETCH */
};
static const int sKartSecondLevelMileage[13] = {
    1590,  /* CHARA_MARIO */
    3030,  /* CHARA_LUIGI */
    2790,  /* CHARA_WARIO */
    1710,  /* CHARA_PEACH */
    2310,  /* CHARA_BOWSER */
    2910,  /* CHARA_TOAD */
    1830,  /* CHARA_DK */
    2190,  /* CHARA_YOSHI */
    2550,  /* CHARA_PACMAN */
    1950,  /* CHARA_MSPACMAN */
    2670,  /* CHARA_BLINKY */
    2070,  /* CHARA_WALUIGI */
    2430,  /* CHARA_MAMETCH */
};

/* Weight class (0 light .. 3 heavy, by the values: Toad, Ms. Pac-Man and
 * Mametchi 0; Wario, Bowser and DK 3); the text is LANG_KART_CLASS + class. */
static const int sCharacterWeightClass[13] = {
    2,     /* CHARA_MARIO */
    2,     /* CHARA_LUIGI */
    3,     /* CHARA_WARIO */
    1,     /* CHARA_PEACH */
    3,     /* CHARA_BOWSER */
    0,     /* CHARA_TOAD */
    3,     /* CHARA_DK */
    1,     /* CHARA_YOSHI */
    2,     /* CHARA_PACMAN */
    0,     /* CHARA_MSPACMAN */
    1,     /* CHARA_BLINKY */
    2,     /* CHARA_WALUIGI */
    0,     /* CHARA_MAMETCH */
};

#endif /* GAME_KART_CLASS_TABLES_H */
