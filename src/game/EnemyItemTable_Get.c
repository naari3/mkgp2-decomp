extern void *Alloc(int size);
extern void *g_enemyItemTableInstance;

void *EnemyItemTable_Get(void) {
    if (g_enemyItemTableInstance == 0) {
        g_enemyItemTableInstance = Alloc(1);
    }
    return g_enemyItemTableInstance;
}
