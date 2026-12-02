extern void *g_enemyParam4Player;
extern char lbl_803BD08C[];
extern void MemoryManager_TimedFree(void *);
extern void DebugPrintf(const char *fmt, ...);

static inline void DeleteSingleton(void *p) {
    if (p != 0) {
        DebugPrintf(lbl_803BD08C);
        MemoryManager_TimedFree(p);
    }
}

void clEnemyParam4Player_Release(void) {
    if (g_enemyParam4Player != 0) {
        DeleteSingleton(g_enemyParam4Player);
    }
    g_enemyParam4Player = 0;
}
