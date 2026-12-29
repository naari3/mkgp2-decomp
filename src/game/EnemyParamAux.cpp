/*
 * A second, empty singleton next to clEnemyParam (clEnemyParam.cpp; the constant getters come first).
 *
 * One unit: the release/get pair is how every singleton unit here ends, and
 * the pointer at 0x806D18C0 sits alone in its own 8-byte .sbss slot, as the
 * single variable of a unit does (the main singleton's slot comes right
 * before it and belongs to the previous unit).
 */
#include "game/types/operator_new.h"
#include "game/clEnemyParam.h"
#include "game/EnemyParamAux.h"
EnemyParamAux *g_enemyParamAux;

EnemyParamAux *EnemyParam_GetAux(void) {
    if (g_enemyParamAux == 0) {
        g_enemyParamAux = new EnemyParamAux;
    }
    return g_enemyParamAux;
}

void EnemyParam_ReleaseAux(void) {
    if (g_enemyParamAux != 0) {
        delete g_enemyParamAux;
    }
    g_enemyParamAux = 0;
}

int PathFollower_GetCooldownSeconds(void) { return 5; }

int PathFollower_GetCooldown2Seconds(void) { return 5; }

int EnemyParam_GetStartPhaseSeconds(void) { return 4; }

float *EnemyParam_GetKartSpeedScales(void) { return (float *)kAIKartSpeedScales; }

/* Constant getters of the enemy parameters. The slip scale (60, a percent)
 * scales the AI kart's drift slip in clEnemyRunInterface. */
float EnemyParam_GetSlipScalePercent(void) { return 60.0f; }
