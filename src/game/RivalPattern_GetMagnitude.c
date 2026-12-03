#include "game/types/RivalPatternEntry.h"

extern RivalPatternEntry lbl_804E21C4[];
extern const float FLOAT_defaultBonus;

float RivalPattern_GetMagnitude(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return lbl_804E21C4[idx].magnitude;
}

int RivalPattern_GetAvoidTimer(int idx) {
    if (idx < 0) {
        return 0;
    }
    return lbl_804E21C4[idx].avoidTimer;
}

int RivalPattern_GetAvoidMode(int idx) {
    if (idx < 0) {
        return -1;
    }
    return lbl_804E21C4[idx].avoidMode;
}
