#ifndef GAME_TYPES_GROUPBONUSRULE_H
#define GAME_TYPES_GROUPBONUSRULE_H

#include "game/types/PathCond.h"

/* One row of g_groupBonusRules: GroupBonusRule_Find takes the first row whose
 * race condition matches; the AI reads radius, minCount and bonus through
 * the GroupBonusRule_Get* getters. */
typedef struct GroupBonusRule {
    PathCond cond;
    float radius;
    int minCount;
    float bonus;
} GroupBonusRule;

#endif /* GAME_TYPES_GROUPBONUSRULE_H */
