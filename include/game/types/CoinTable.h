#ifndef GAME_TYPES_COINTABLE_H
#define GAME_TYPES_COINTABLE_H

/* One coin step: at or past `threshold` (a time, distance or count,
 * depending on the mini-game) the player gets `coins`. A table ends with
 * {-1, -1}. */
typedef struct MiniGameStep {
    int threshold;
    int coins;
} MiniGameStep;

/* What NokoNokoChallenge_GetCoinDivisor points at for the current course:
 * a plain divisor (one coin every N, DK / RB / YI), the coins for 1 to 4
 * objects knocked down (KP), or the course's step table (MR / WC / PC / DN). */
typedef union CoinTable {
    int divisor;
    int byCount[4];
    const MiniGameStep *steps;
} CoinTable;

#endif /* GAME_TYPES_COINTABLE_H */
