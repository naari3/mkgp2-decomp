#include "game/types/GroupBonusRule.h"

extern int g_gameMode;
extern int g_cupId;
extern int g_ccClass;
extern int g_roundIndex;
extern int lbl_806CFF0C;
extern GroupBonusRule g_groupBonusRules[];

static inline unsigned char PathCond_Matches(PathCond c) {
    if (c.mode != -1 && c.mode != g_gameMode) {
        return 0;
    }
    if (c.cup != -1 && c.cup != g_cupId) {
        return 0;
    }
    if (c.ccClass != -1 && c.ccClass != g_ccClass) {
        return 0;
    }
    if (c.round != -1 && c.round != g_roundIndex) {
        return 0;
    }
    return 1;
}

int GroupBonusRule_Find(void) {
    int i;

    for (i = 0; i < lbl_806CFF0C; i++) {
        if (PathCond_Matches(g_groupBonusRules[i].cond)) {
            return i;
        }
    }
    return -1;
}
