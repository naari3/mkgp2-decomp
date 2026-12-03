extern void MemoryManager_TimedFree(void *p);
extern void *g_enemyItemTableInstance;

void EnemyItemTable_Release(void) {
    if (g_enemyItemTableInstance != 0) {
        MemoryManager_TimedFree(g_enemyItemTableInstance);
    }
    g_enemyItemTableInstance = 0;
}
