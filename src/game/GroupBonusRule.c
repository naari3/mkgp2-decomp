#include "game/types/GroupBonusRule.h"

extern GroupBonusRule lbl_804E3644[];
extern const float FLOAT_defaultBonus;

float GroupBonusRule_GetBonus(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return lbl_804E3644[idx].bonus;
}

int GroupBonusRule_GetMinCount(int idx) {
    if (idx < 0) {
        return 0;
    }
    return lbl_804E3644[idx].minCount;
}

float GroupBonusRule_GetRadius(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return lbl_804E3644[idx].radius;
}
