#ifndef GAME_TYPES_CLENEMYPARAM_H
#define GAME_TYPES_CLENEMYPARAM_H

/* The enemy item-list table GetEnemyParam creates on first use (six list
 * ids, -1 = none); clEnemyParam_FillItemListIds fills it per race. The
 * constructor is defined where it is used (clEnemyParam.cpp). */
typedef struct clEnemyParam clEnemyParam;
struct clEnemyParam {
#ifdef __cplusplus
    inline clEnemyParam();
#endif
    int itemListIds[6];
};

#endif /* GAME_TYPES_CLENEMYPARAM_H */
