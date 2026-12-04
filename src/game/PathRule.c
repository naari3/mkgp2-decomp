/* ---- PathRule.c ---- */
#include "game/types/KartCond.h"
#include "game/types/PathVariantEntry.h"

extern PathVariantEntry g_pathRules[];

int PathRule_GetPath(int idx) {
    if (idx < 0) {
        return 0;
    }
    return g_pathRules[idx].variantB;
}

int PathRule_GetKind(int idx) {
    if (idx < 0) {
        return -1;
    }
    return g_pathRules[idx].variantA;
}

/* ---- PathRule_FindNext.c ---- */
#pragma push
#pragma exceptions on
#include "game/types/KartCond.h"

extern int g_gameMode;
extern int g_cupId;
extern int g_ccClass;
extern int g_roundIndex;

#include "game/types/PathVariantEntry.h"

extern int g_pathRuleCount;
extern PathVariantEntry g_pathRules[];

static inline unsigned char KartCond_MatchesRace(KartCond c) {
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

int PathRule_FindNext(int kart, int prev) {
    int i;

    if (g_pathRuleCount <= prev + 1) {
        return -1;
    }
    for (i = prev + 1; i < g_pathRuleCount; i++) {
        if (KartCond_MatchesRace(g_pathRules[i].cond)) {
            if (g_pathRules[i].kart == -1 || kart == g_pathRules[i].kart) {
                return i;
            }
        }
    }
    return -1;
}
#pragma pop
