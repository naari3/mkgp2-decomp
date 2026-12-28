/*
 * A second, empty singleton next to EnemyItemTable (EnemyItemTable.cpp).
 *
 * One unit: the release/get pair is how every singleton unit here ends, and
 * the pointer at 0x806D1890 sits alone in its own 8-byte .sbss slot, as the
 * single variable of a unit does (the main singleton's slot comes right
 * before it and belongs to the previous unit).
 */
#include "game/types/operator_new.h"
#include "game/EnemyItemTableAux.h"
EnemyItemTableAux *g_enemyItemTableAux;

EnemyItemTableAux *EnemyItemTableAux::Get(void) {
    if (g_enemyItemTableAux == 0) {
        g_enemyItemTableAux = new EnemyItemTableAux;
    }
    return g_enemyItemTableAux;
}

void EnemyItemTableAux::Release(void) {
    if (g_enemyItemTableAux != 0) {
        delete g_enemyItemTableAux;
    }
    g_enemyItemTableAux = 0;
}
