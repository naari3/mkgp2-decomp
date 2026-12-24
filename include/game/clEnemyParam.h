#ifndef GAME_CLENEMYPARAM_H
#define GAME_CLENEMYPARAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartTuningEntry;
struct GPSpeedParams;
typedef struct clEnemyParam clEnemyParam;

#ifdef __cplusplus
extern "C" {
#endif

/* The parameter object is a singleton; these read the tables and ignore it. */
clEnemyParam *GetEnemyParam(void);
int *AI_GetItemList(clEnemyParam *, int, int, int, int);
struct KartTuningEntry *GetKartTuningEntry(clEnemyParam *, int, int, int);
struct GPSpeedParams *GetKartTuningGPSpeedParams(clEnemyParam *, int, int, int);
float GetKartTuningSpeedFactor(clEnemyParam *, int, int, int);
float GetBaseSpeedMax(clEnemyParam *, int, int);
float GetBaseSpeedMin(clEnemyParam *, int, int);
void clEnemyParam_FillItemListIds(clEnemyParam *param, int mode, int cup, int round);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYPARAM_H */
