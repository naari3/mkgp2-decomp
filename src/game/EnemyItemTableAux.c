/*
 * A second, empty singleton next to EnemyItemTable (EnemyItemTable.c).
 *
 * One unit: the release/get pair is how every singleton unit here ends, and
 * the pointer at 0x806D1890 sits alone in its own 8-byte .sbss slot, as the
 * single variable of a unit does (the main singleton's slot comes right
 * before it and belongs to the previous unit).
 */
extern void *Alloc(int size);
extern void MemoryManager_TimedFree(void *p);
void *g_enemyItemTableAux;

void EnemyItemTable_ReleaseAux(void) {
    if (g_enemyItemTableAux != 0) {
        MemoryManager_TimedFree(g_enemyItemTableAux);
    }
    g_enemyItemTableAux = 0;
}

void *EnemyItemTable_GetAux(void) {
    if (g_enemyItemTableAux == 0) {
        g_enemyItemTableAux = Alloc(1);
    }
    return g_enemyItemTableAux;
}
