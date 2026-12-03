#include "game/types/EnemyRunChance.h"

extern EnemyRunChance g_enemyRunChances[];
extern const float FLOAT_defaultBonus;

float EnemyRunChance_GetRate(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return g_enemyRunChances[idx].rate;
}

int EnemyRunChance_GetFrames(int idx) {
    if (idx < 0) {
        return 0;
    }
    return g_enemyRunChances[idx].frames;
}
