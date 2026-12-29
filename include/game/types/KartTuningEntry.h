#ifndef GAME_TYPES_KARTTUNINGENTRY_H
#define GAME_TYPES_KARTTUNINGENTRY_H

/* The speed bonus of the AI kart nearest the player in a grand prix
 * (GetKartTuningGPSpeedParams, clEnemyThinkBox NearPlayerBonus): while within the
 * distance, the kart gets A + B; behind* applies when it is behind the
 * player (+10 in the tables), ahead* when it is ahead (-5). */
typedef struct GPSpeedParams {
    float behindDistance, behindA, behindB;
    float aheadDistance, aheadA, aheadB;
    float duration;  /* seconds the bonus lasts when ahead; then a quarter of it off */
} GPSpeedParams;

/* One AI kart's row of clEnemyParam.cpp's g_kartTuningTable and
 * g_kartTuningTableNonRace (by cup, round and kart). */
typedef struct KartTuningEntry {
    float speedFactor;      /* 0x00 GetKartTuningSpeedFactor */
    float accelRate;        /* 0x04 scales the min/max speed step (clEnemyRunInterface) */
    float unk08;            /* 0x08 0 .. 100 in the tables; no code reads it */
    float unk0C;            /* 0x0C the same */
    GPSpeedParams gpSpeed;  /* 0x10 */
    int runType;            /* 0x2C odd: AIRun2, even: AIRun1 (clEnemyThink) */
    float steerGain;        /* 0x30 clEnemyRunInterface steering gain */
    int unk34[7];           /* 0..9, or -1 in unused rows; no code reads them */
    int avoidMode;          /* 0x50 1: no path avoidance (clEnemyThinkBox); 0 in every row */
    int unk54[2];           /* not read either */
    float AccelRate();
} KartTuningEntry;

#endif /* GAME_TYPES_KARTTUNINGENTRY_H */
