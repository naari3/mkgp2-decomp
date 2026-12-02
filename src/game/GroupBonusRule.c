#include "game/types/Entry_804E3644.h"

extern Entry_804E3644 lbl_804E3644[];
extern const float FLOAT_defaultBonus;

float GroupBonusRule_GetBonus(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return lbl_804E3644[idx].f10;
}

int GroupBonusRule_GetMinCount(int idx) {
    if (idx < 0) {
        return 0;
    }
    return lbl_804E3644[idx].fC;
}

float GroupBonusRule_GetRadius(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return lbl_804E3644[idx].f8;
}
