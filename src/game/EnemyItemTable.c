#include "game/types/TableEntry_8049BC30.h"

extern TableEntry_8049BC30 g_enemyItemTable[];

int EnemyItemTable_GetEffectKind(void *self, int idx) { return g_enemyItemTable[idx].effectKind; }
int EnemyItemTable_HasPushBack(void *self, int idx) { return g_enemyItemTable[idx].pushBack; }
int EnemyItemTable_GetDriveType(void *self, int idx) { return g_enemyItemTable[idx].driveType; }
int EnemyItemTable_GetReaction(void *self, int idx) { return g_enemyItemTable[idx].reaction; }
float EnemyItemTable_GetDriveParam(void *self, int idx) { return g_enemyItemTable[idx].driveParam; }
int EnemyItemTable_GetCooldown(void *self, int idx) { return g_enemyItemTable[idx].cooldown; }
int EnemyItemTable_GetPosture(void *self, int idx) { return g_enemyItemTable[idx].posture; }
int EnemyItemTable_GetDuration(void *self, int idx) { return g_enemyItemTable[idx].duration; }
