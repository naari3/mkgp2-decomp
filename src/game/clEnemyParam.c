#include "game/types/GroupBonusRule.h"
#include "game/types/KartCond.h"
#include "game/types/DistanceBonusEntry.h"
#include "game/types/ItemUseProbEntry.h"
#include "game/types/ItemTargeting.h"
#include "game/types/RangeEntry.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/ItemSuppressionEntry.h"
#include "game/types/EnemyRunChance.h"
#include "game/types/RivalPatternEntry.h"
#include "game/types/PathCond.h"
#include "game/types/LateralOffsetEntry.h"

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

extern int g_gameMode;
extern int g_cupId;
extern int g_ccClass;
extern int g_roundIndex;
extern int lbl_806CFF0C;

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

extern int AI_CalcDistanceSpeedBonus_data_806CFF08;
extern DistanceBonusEntry g_aiDistanceBonusTable[];

static inline unsigned char KartCond_Matches(KartCond c, int kart) {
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
    if (c.kart != -1 && kart != -1 && c.kart != kart) {
        return 0;
    }
    return 1;
}

float AI_CalcDistanceSpeedBonus(int kart, int row, int col) {
    int i;

    for (i = 0; i < AI_CalcDistanceSpeedBonus_data_806CFF08; i++) {
        if (KartCond_Matches(g_aiDistanceBonusTable[i].cond, kart)) {
            return g_aiDistanceBonusTable[i].bonus[row][col];
        }
    }
    return FLOAT_defaultBonus;
}

extern int AI_RollItemUseProbability_data_806CFF04;
extern ItemUseProbEntry g_itemUseProbTable[];
extern float PseudoRandom_Next(void);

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

int AI_RollItemUseProbability(int kart) {
    int i;

    for (i = 0; i < AI_RollItemUseProbability_data_806CFF04; i++) {
        if (KartCond_MatchesRace(g_itemUseProbTable[i].cond)) {
            if (g_itemUseProbTable[i].kart == -1 || kart == g_itemUseProbTable[i].kart) {
                if (PseudoRandom_Next() <= g_itemUseProbTable[i].probability) {
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}

extern ItemTargeting g_itemTargetingTable[];
extern const float FLOAT_deg2rad;
extern const float lbl_806DA2A8;
extern float Vec3_DistanceSqrt(void *from, void *to);
extern float Vec3_HorizontalYawTo(void *from, void *to);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);

int AI_CheckTargetInRange(int item, void *from, void *to, float heading) {
    float diff;

    if (item < 0 || item > 0x115) {
        return 0;
    }
    switch (g_itemTargetingTable[item].mode) {
    case -1:
        if (g_itemTargetingTable[item].range < FLOAT_defaultBonus) {
            return 1;
        }
        if (Vec3_DistanceSqrt(from, to) < g_itemTargetingTable[item].range) {
            return 1;
        }
        break;
    case 0:
    case 1:
        if (Vec3_DistanceSqrt(from, to) < g_itemTargetingTable[item].range) {
            if (g_itemTargetingTable[item].mode == 0) {
                diff = FAbs_FloatAsDouble(BuildOrientationFromYaw(Vec3_HorizontalYawTo(from, to) - heading));
            } else {
                diff = FAbs_FloatAsDouble(BuildOrientationFromYaw(Vec3_HorizontalYawTo(from, to) - (lbl_806DA2A8 + heading)));
            }
            if (diff < FLOAT_deg2rad * g_itemTargetingTable[item].angle) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

extern int lbl_806CFF00;
extern RangeEntry lbl_804E27B0[];
extern PcbSyncSnapshot *SyncSlot_GetRecv(void);

int fn_801DD1B0(void) {
    int i;

    for (i = 0; i < lbl_806CFF00; i++) {
        if (KartCond_MatchesRace(lbl_804E27B0[i].cond)) {
            float t = PseudoRandom_Next();
            if (g_gameMode == 2) {
                t = SyncSlot_GetRecv()->randomSeed / 255.0f;
            }
            return lbl_804E27B0[i].minValue + t * (lbl_804E27B0[i].maxValue - lbl_804E27B0[i].minValue);
        }
    }
    return 0;
}

extern int g_itemSuppressionCount;
extern ItemSuppressionEntry g_itemSuppressionTable[];

int AI_CheckItemSuppression(int kart, int item, int value) {
    int i;

    for (i = 0; i < g_itemSuppressionCount; i++) {
        if (KartCond_Matches(g_itemSuppressionTable[i].cond, kart)) {
            if (g_itemSuppressionTable[i].item == -1 || item == g_itemSuppressionTable[i].item - 1) {
                if (g_itemSuppressionTable[i].minValue <= value && value <= g_itemSuppressionTable[i].maxValue) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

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
extern int g_raceCounter;
extern int g_roundIndex, g_tableVariant, g_cupId, g_gameMode, g_ccClass;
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
    if (g_raceCounter <= 0) variant = 0;
    if (cup > 9) cup -= 9;
    bonus = FLOAT_defaultBonus;
    if (g_gameMode == 0) {
        int course = cup - 1;
        if (!FindBonus(g_ccClass, kAILapBonusRuleTable_RaceCourse[variant][course], round, kart, laps, difference, rank, &bonus)) {
            int course = cup - 1;
            FindBonus(g_ccClass, kAILapBonusRuleTable_RaceFallback[variant][course][round], round, kart, laps, difference, rank, &bonus);
        }
    } else {
        /* fakematch (hand): the common table goes through a cast of its own
         * type. With the cast the bonus read folds the member offset into
         * the index (`addi rI, rI, 0x10; lfsx f1, rBase, rI`) as the target
         * does for this copy only; without it the offset is the load's
         * displacement (docs/regalloc_patterns.md section 135).
         * natural: unknown; probably the table's declared type differs from
         * the parameter's, so that the call converts it. */
        if (!FindBonus(g_ccClass, (const AILapRule *)kAILapBonusRules_NonRaceCommon, round, kart, laps, difference, rank, &bonus)) {
            int course = cup - 1;
            FindBonus(g_ccClass, kAILapBonusRuleTable_NonRace[g_ccClass][course][round >= 4 ? round - 4 : round], round, kart, laps, difference, rank, &bonus);
        }
    }
    return bonus;
}

extern EnemyRunChance g_enemyRunChances[];

float EnemyRunChance_GetRate(int idx) {
    if (idx < 0) {
        return FLOAT_defaultBonus;
    }
    return g_enemyRunChances[idx].rate;
}

int EnemyRunChance_GetFrames(int idx) {
    if (idx < 0) {
        return 0;
    }
    return g_enemyRunChances[idx].frames;
}

extern int lbl_806CFEF8;

int EnemyRunChance_Pick(int kart) {
    int i;

    for (i = 0; i < lbl_806CFEF8; i++) {
        if (KartCond_Matches(g_enemyRunChances[i].cond, kart)) {
            if (PseudoRandom_Next() <= g_enemyRunChances[i].chance) {
                return i;
            }
            return -1;
        }
    }
    return -1;
}

extern RivalPatternEntry g_rivalPatterns[];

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

extern int RivalAvoidance_CalcPattern_data_806CFEF4;

int RivalAvoidance_CalcPattern(int kart, int rank, float distance) {
    int group;
    int i;

    switch (rank) {
    case 0:
    case 1:
    case 2:
    case 3:
        group = 0;
        break;
    case 6:
        group = 1;
        break;
    default:
        return -1;
    }
    for (i = 0; i < RivalAvoidance_CalcPattern_data_806CFEF4; i++) {
        if (KartCond_MatchesRace(g_rivalPatterns[i].cond)) {
            if ((g_rivalPatterns[i].kart == -1 || kart == g_rivalPatterns[i].kart) &&
                distance < g_rivalPatterns[i].maxDistance &&
                (g_rivalPatterns[i].group == -1 || group == g_rivalPatterns[i].group)) {
                return i;
            }
        }
    }
    return -1;
}

extern int LateralOffset_GetMagnitude_data_806CFEF0;
extern LateralOffsetEntry g_lateralOffsetTable[];

float LateralOffset_GetMagnitude(int kart) {
    int i;

    for (i = 0; i < LateralOffset_GetMagnitude_data_806CFEF0; i++) {
        if (PathCond_Matches(g_lateralOffsetTable[i].cond)) {
            if (g_lateralOffsetTable[i].kart == -1 || kart == g_lateralOffsetTable[i].kart) {
                return g_lateralOffsetTable[i].magnitude;
            }
        }
    }
    return FLOAT_defaultBonus;
}

/* clEnemyParam4Player (the name is in its _ct/_dt debug strings): per-course
 * enemy tuning for GP, indexed by cup, cc class and round. */
typedef struct CourseTuning {
    int pad_0;
    float boostBonus;
    float leadGap;
    float brakePenalty;
    float trailGap;
    float bonus;
    int count;
    float bonusAlt;
    int value;
    float bonus2;
    int count2;
    float bonus2Alt;
    int value2;
} CourseTuning;

extern unsigned char g_nonFirstFinishFlag;

static inline int CourseTuning_Index(void) {
    int cup = g_cupId;
    int round = g_roundIndex;
    if (cup < 1 || cup >= 9) {
        return 0;
    }
    return (cup - 1) * 0x18 + g_ccClass * 8 + round;
}

static inline CourseTuning *CourseTuning_Get(void) {
    if (g_gameMode == 0) {
        return (CourseTuning *)&g_aiCourseTuning[CourseTuning_Index()];
    }
    return 0;
}

int clEnemyParam4Player_GetHitPenaltyFrames(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t == 0) {
        return 0;
    }
    if (g_nonFirstFinishFlag) {
        return t->value2;
    }
    return t->value;
}

float clEnemyParam4Player_GetHitPenalty(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t == 0) {
        return FLOAT_defaultBonus;
    }
    if (g_nonFirstFinishFlag) {
        return t->bonus2Alt;
    }
    return t->bonusAlt;
}

int clEnemyParam4Player_GetBonkPenaltyFrames(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t == 0) {
        return 0;
    }
    if (g_nonFirstFinishFlag) {
        return t->count2;
    }
    return t->count;
}

float clEnemyParam4Player_GetBonkPenalty(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t == 0) {
        return FLOAT_defaultBonus;
    }
    if (g_nonFirstFinishFlag) {
        return t->bonus2;
    }
    return t->bonus;
}

float clEnemyParam4Player_GetTrailGap(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t != 0) {
        return t->trailGap;
    }
    return FLOAT_defaultBonus;
}

float clEnemyParam4Player_GetBrakePenalty(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t != 0) {
        return t->brakePenalty;
    }
    return FLOAT_defaultBonus;
}

float clEnemyParam4Player_GetLeadGap(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t != 0) {
        return t->leadGap;
    }
    return FLOAT_defaultBonus;
}

float clEnemyParam4Player_GetBoostBonus(void) {
    CourseTuning *t = CourseTuning_Get();
    if (t != 0) {
        return t->boostBonus;
    }
    return FLOAT_defaultBonus;
}

