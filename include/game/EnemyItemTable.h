#ifndef GAME_ENEMYITEMTABLE_H
#define GAME_ENEMYITEMTABLE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *EnemyItemTable_Get(void);
int EnemyItemTable_GetDuration(void *tbl, int item);
int EnemyItemTable_GetPosture(int ctx, int item);
void EnemyItemTable_Release(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENEMYITEMTABLE_H */
