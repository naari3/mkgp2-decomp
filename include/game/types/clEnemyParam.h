#ifndef GAME_TYPES_CLENEMYPARAM_H
#define GAME_TYPES_CLENEMYPARAM_H

/* The enemy item-list table GetEnemyParam creates on first use (six list
 * ids, -1 = none); clEnemyParam::FillItemListIds fills it per race. The
 * constructor is defined where it is used (clEnemyParam.cpp). */
typedef struct clEnemyParam clEnemyParam;
struct clEnemyParam {
#ifdef __cplusplus
    inline clEnemyParam();
    void FillItemListIds(int mode, int cup, int round);
    int *GetItemList(int mode, int cup, int round, int kart);
    struct GPSpeedParams *GetKartTuningGPSpeedParams(int cup, int round, int kart);
    float GetKartTuningSpeedFactor(int cup, int round, int kart);
    struct KartTuningEntry *GetKartTuningEntry(int cup, int round, int kart);
    float GetBaseSpeedMax(int cup, int round);
    float GetBaseSpeedMin(int cup, int round);
    bool IsDebugTextOn();
#endif
    int itemListIds[6];
};

#endif /* GAME_TYPES_CLENEMYPARAM_H */
