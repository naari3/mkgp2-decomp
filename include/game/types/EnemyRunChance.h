#ifndef GAME_TYPES_ENEMYRUNCHANCE_H
#define GAME_TYPES_ENEMYRUNCHANCE_H

#include "game/types/KartCond.h"

/* One row of g_enemyRunChances: the first row whose race/kart condition
 * matches is taken with probability `chance` (EnemyRunChance_Pick).
 * clEnemyRunInterface then stores `frames` (180 or 300) and `rate`
 * divided by 60 three times. */
typedef struct EnemyRunChance {
    KartCond cond;
    float chance;
    int frames;
    float rate;
} EnemyRunChance;

#endif /* GAME_TYPES_ENEMYRUNCHANCE_H */
