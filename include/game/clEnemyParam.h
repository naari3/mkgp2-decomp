#ifndef GAME_CLENEMYPARAM_H
#define GAME_CLENEMYPARAM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartTuningEntry;

#ifdef __cplusplus
extern "C" {
#endif

int *AI_GetItemList(void *, int, int, int, int);
void *GetEnemyParam(void);
struct KartTuningEntry *GetKartTuningEntry(void *, int, int, int);
void clEnemyParam_FillItemListIds(void *param, int mode, int cup, int round);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYPARAM_H */
