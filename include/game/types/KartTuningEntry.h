#ifndef GAME_TYPES_KARTTUNINGENTRY_H
#define GAME_TYPES_KARTTUNINGENTRY_H

/* The catch-up speeds of an AI kart against the nearest rival
 * (GetKartTuningGPSpeedParams). */
typedef struct GPSpeedParams {
    float normalDistance, normalA, normalB;
    float retreatDistance, retreatA, retreatB;
    float cooldown;
} GPSpeedParams;

/* One AI kart's row of clEnemyParam.cpp's g_kartTuningTable and
 * g_kartTuningTableNonRace (by cup, round and kart). */
typedef struct KartTuningEntry {
    float speedFactor;      /* 0x00 GetKartTuningSpeedFactor */
    float accelRate;        /* 0x04 scales the min/max speed step (clEnemyRunInterface) */
    /* 0x08, 0x0C: 0 .. 100 in the tables; no code reads them, so nothing
     * tells what they are for. */
    float unk08;
    float unk0C;
    GPSpeedParams gpSpeed;  /* 0x10 */
    int runType;            /* 0x2C odd: AIRun2, even: AIRun1 (clEnemyThink) */
    float steerGain;        /* 0x30 clEnemyRunInterface steering gain */
    int unk34[7];           /* 0..9, or -1 in unused rows */
    int avoidMode;          /* 0x50 1: no path avoidance (clEnemyThinkBox); 0 in every row */
    int unk54[2];
} KartTuningEntry;

#endif /* GAME_TYPES_KARTTUNINGENTRY_H */
