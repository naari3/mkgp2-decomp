#ifndef GAME_TYPES_CLENEMYPARAM_H
#define GAME_TYPES_CLENEMYPARAM_H

/* The enemy item-list table GetEnemyParam creates on first use (six list
 * ids, -1 = none); clEnemyParam::FillItemListIds fills it per race. The
 * constructor and the destructor are defined where it is used (clEnemyParam.cpp). */
typedef struct clEnemyParam clEnemyParam;
struct clEnemyParam {
    inline clEnemyParam();
    inline ~clEnemyParam();
    void FillItemListIds(int mode, int cup, int round);
    int *GetItemList(int mode, int cup, int round, int kart);
    struct GPSpeedParams *GetKartTuningGPSpeedParams(int cup, int round, int kart);
    float GetKartTuningSpeedFactor(int cup, int round, int kart);
    struct KartTuningEntry *GetKartTuningEntry(int cup, int round, int kart);
    float GetBaseSpeedMax(int cup, int round);
    float GetBaseSpeedMin(int cup, int round);
    bool IsDebugTextOn();
    int itemListIds[6];
};

/* clEnemyParam4Player (the name is in its _ct/_dt debug strings): an empty
 * singleton whose getters read the per-course GP tuning for the current cup,
 * cc class and round. The constructor and the destructor are defined in clEnemyParam.cpp. */
struct clEnemyParam4Player {
    unsigned char dummy;

    inline clEnemyParam4Player();
    inline ~clEnemyParam4Player();
    int GetHitPenaltyFrames();
    float GetHitPenalty();
    int GetBonkPenaltyFrames();
    float GetBonkPenalty();
    float GetTrailGap();
    float GetBrakePenalty();
    float GetLeadGap();
    float GetBoostBonus();
    static void Release(void);
    static clEnemyParam4Player *Get(void);
};

#endif /* GAME_TYPES_CLENEMYPARAM_H */
