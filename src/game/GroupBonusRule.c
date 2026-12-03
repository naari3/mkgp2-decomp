#include "game/types/GroupBonusRule.h"

extern GroupBonusRule g_groupBonusRules[];
extern const float FLOAT_defaultBonus;

float GroupBonusRule_GetBonus(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return g_groupBonusRules[idx].bonus;
}

int GroupBonusRule_GetMinCount(int idx) {
    if (idx < 0) {
        return 0;
    }
    return g_groupBonusRules[idx].minCount;
}

float GroupBonusRule_GetRadius(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return g_groupBonusRules[idx].radius;
}
