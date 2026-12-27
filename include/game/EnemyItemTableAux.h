#ifndef GAME_ENEMYITEMTABLEAUX_H
#define GAME_ENEMYITEMTABLEAUX_H

/* Functions of EnemyItemTableAux.c that other units call. */

#ifdef __cplusplus
extern "C" {
#endif

void *EnemyItemTable_GetAux(void);
void EnemyItemTable_ReleaseAux(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENEMYITEMTABLEAUX_H */
