#ifndef GAME_ENEMYITEMTABLE_H
#define GAME_ENEMYITEMTABLE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


/* The computer karts' item reaction table. The object itself is empty
 * (EnemyItemTable_Get allocates one byte); the readers index
 * g_enemyItemTable by item id. */
typedef struct EnemyItemTable EnemyItemTable;

#ifdef __cplusplus
extern "C" {
#endif

EnemyItemTable *EnemyItemTable_Get(void);
int EnemyItemTable_GetEffectKind(EnemyItemTable *self, int item);
int EnemyItemTable_HasPushBack(EnemyItemTable *self, int item);
int EnemyItemTable_GetDriveType(EnemyItemTable *self, int item);
int EnemyItemTable_GetReaction(EnemyItemTable *self, int item);
float EnemyItemTable_GetDriveParam(EnemyItemTable *self, int item);
int EnemyItemTable_GetCooldown(EnemyItemTable *self, int item);
int EnemyItemTable_GetPosture(EnemyItemTable *self, int item);
int EnemyItemTable_GetDuration(EnemyItemTable *self, int item);
void EnemyItemTable_Release(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENEMYITEMTABLE_H */
