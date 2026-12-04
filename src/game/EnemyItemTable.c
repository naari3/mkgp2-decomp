/* ---- EnemyItemTable.c ---- */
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

/* ---- EnemyItemTable_Release.c ---- */
#pragma push
#pragma exceptions on
extern void MemoryManager_TimedFree(void *p);
extern void *g_enemyItemTableInstance;

void EnemyItemTable_Release(void) {
    if (g_enemyItemTableInstance != 0) {
        MemoryManager_TimedFree(g_enemyItemTableInstance);
    }
    g_enemyItemTableInstance = 0;
}
#pragma pop

/* ---- EnemyItemTable_Get.c ---- */
#pragma push
#pragma exceptions on
extern void *Alloc(int size);
extern void *g_enemyItemTableInstance;

void *EnemyItemTable_Get(void) {
    if (g_enemyItemTableInstance == 0) {
        g_enemyItemTableInstance = Alloc(1);
    }
    return g_enemyItemTableInstance;
}
#pragma pop
