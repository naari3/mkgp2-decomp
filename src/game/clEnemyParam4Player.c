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

extern const float FLOAT_defaultBonus;
extern int g_ccClass;
extern int g_cupId;
extern int g_gameMode;
extern unsigned char g_nonFirstFinishFlag;
extern int g_roundIndex;
extern CourseTuning AI_CalcLapSpeedBonus_rodata_803A0908[];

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
        return &AI_CalcLapSpeedBonus_rodata_803A0908[CourseTuning_Index()];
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
