#include "game/types/EnemyRunChance.h"

extern EnemyRunChance lbl_804E2404[];
extern const float FLOAT_defaultBonus;

float EnemyRunChance_GetRate(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return lbl_804E2404[idx].rate;
}

int EnemyRunChance_GetFrames(int idx) {
    if (idx < 0) {
        return 0;
    }
    return lbl_804E2404[idx].frames;
}
