#ifndef GAME_TYPES_ENEMYSTARTDASH_H
#define GAME_TYPES_ENEMYSTARTDASH_H

#include "game/types/KartCond.h"

/* One row of g_enemyStartDashes, the computer karts' dash off the start
 * line: when a kart is made (clEnemyThinkManager), the first row whose race/kart
 * condition matches is taken with probability `chance` (EnemyStartDash_Pick).
 * clEnemyRunInterface then pushes the kart forward by speed / 60^3 a frame
 * for `frames` frames of movement (180 or 300) and lets the push fade.
 * Kart 1 always dashes, kart 5 never; the versus row is off. */
typedef struct EnemyStartDash {
    KartCond cond;
    float chance;
    int frames;
    float speed;
} EnemyStartDash;

#endif /* GAME_TYPES_ENEMYSTARTDASH_H */
