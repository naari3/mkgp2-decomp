#include "game/types/RivalPatternEntry.h"

extern RivalPatternEntry g_rivalPatterns[];
extern const float FLOAT_defaultBonus;

float RivalPattern_GetMagnitude(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return g_rivalPatterns[idx].magnitude;
}

int RivalPattern_GetAvoidTimer(int idx) {
    if (idx < 0) {
        return 0;
    }
    return g_rivalPatterns[idx].avoidTimer;
}

int RivalPattern_GetAvoidMode(int idx) {
    if (idx < 0) {
        return -1;
    }
    return g_rivalPatterns[idx].avoidMode;
}
