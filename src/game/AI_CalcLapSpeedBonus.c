/* Lap speed bonus rules and their shared AI parameter pool. */
typedef struct AILapRule {
    signed char cc, round, kart, remainingLaps;
    int minDifference;
    int maxDifference;
    signed char excludedRank;
    char reserved[3];
    float bonus;
} AILapRule;
#include "game/AI_CalcLapSpeedBonus_pool.h"
extern int lbl_806D12C0;
extern int g_roundIndex, g_tableVariant, g_cupId, g_gameMode, g_ccClass;
extern const float FLOAT_defaultBonus;
static inline unsigned char FindBonus(signed char cc, const AILapRule *table, signed char round,
                                     int kart, signed char laps, int difference, signed char rank, float *bonus) {
    int i = 0;
    for (; table[i].cc != -100; ++i) {
        const AILapRule *p = &table[i];
        if ((p->cc == -1 || cc == p->cc) &&
            (p->round == -1 || round == p->round) &&
            (p->kart == -1 || kart == -1 || kart == p->kart) &&
            (p->remainingLaps == -1 || laps == p->remainingLaps - 1) &&
            p->minDifference <= difference && p->maxDifference >= difference &&
            (p->excludedRank == -1 || rank != p->excludedRank - 1)) {
            *bonus = table[i].bonus;
            return 1;
        }
    }
    return 0;
}
/* The non-race common table is searched by name, not through the table
 * parameter: the target folds the member offset into the index
 * (`addi rI, rI, 0x10; lfsx f1, rBase, rI`) only for this copy.
 * fakematch (hand): the float-array view of the table gives that form.
 * natural: *bonus = kAILapBonusRules_NonRaceCommon[i].bonus; */
static inline unsigned char FindBonusCommon(signed char cc, signed char round,
                                     int kart, signed char laps, int difference, signed char rank, float *bonus) {
    int i = 0;
    for (; kAILapBonusRules_NonRaceCommon[i].cc != -100; ++i) {
        const AILapRule *p = &kAILapBonusRules_NonRaceCommon[i];
        if ((p->cc == -1 || cc == p->cc) &&
            (p->round == -1 || round == p->round) &&
            (p->kart == -1 || kart == -1 || kart == p->kart) &&
            (p->remainingLaps == -1 || laps == p->remainingLaps - 1) &&
            p->minDifference <= difference && p->maxDifference >= difference &&
            (p->excludedRank == -1 || rank != p->excludedRank - 1)) {
            *bonus = ((const float *)kAILapBonusRules_NonRaceCommon)[i * 5 + 4];
            return 1;
        }
    }
    return 0;
}
/* The three rule tables are indexed [variant or cc][course][round or section]
 * (docs/regalloc_patterns.md section 134). `course` is a block local each
 * time: with `cup - 1` written inside the subscript the constant is folded
 * into the load displacement. */
float AI_CalcLapSpeedBonus(int kart, int lapsArg, int difference, int rankArg) {
    signed char rank = rankArg;
    signed char laps = lapsArg;
    int variant;
    int cup;
    signed char round;
    float bonus;
    round = g_roundIndex;
    variant = g_tableVariant;
    cup = g_cupId;
    if (lbl_806D12C0 <= 0) variant = 0;
    if (cup > 9) cup -= 9;
    bonus = FLOAT_defaultBonus;
    if (g_gameMode == 0) {
        int course = cup - 1;
        if (!FindBonus(g_ccClass, kAILapBonusRuleTable_RaceCourse[variant][course], round, kart, laps, difference, rank, &bonus)) {
            int course = cup - 1;
            FindBonus(g_ccClass, kAILapBonusRuleTable_RaceFallback[variant][course][round], round, kart, laps, difference, rank, &bonus);
        }
    } else {
        if (!FindBonusCommon(g_ccClass, round, kart, laps, difference, rank, &bonus)) {
            int course = cup - 1;
            FindBonus(g_ccClass, kAILapBonusRuleTable_NonRace[g_ccClass][course][round >= 4 ? round - 4 : round], round, kart, laps, difference, rank, &bonus);
        }
    }
    return bonus;
}
