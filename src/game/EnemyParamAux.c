/*
 * A second, empty singleton next to clEnemyParam (clEnemyParam.cpp; the constant getters come first).
 *
 * One unit: the release/get pair is how every singleton unit here ends, and
 * the pointer at 0x806D18C0 sits alone in its own 8-byte .sbss slot, as the
 * single variable of a unit does (the main singleton's slot comes right
 * before it and belongs to the previous unit).
 */
extern void *Alloc(int size);
extern void MemoryManager_TimedFree(void *p);
extern void *lbl_806D18C0;

/* Constant getters of the enemy parameters. The slip scale (60, a percent)
 * scales the AI kart's drift slip in clEnemyRunInterface. */
extern const float lbl_806DA2C8;
extern char AI_CalcLapSpeedBonus_rodata_803A01C8[];

float EnemyParam_GetSlipScalePercent(void) { return lbl_806DA2C8; }
void *EnemyParam_GetKartSpeedScales(void) { return AI_CalcLapSpeedBonus_rodata_803A01C8; }
int EnemyParam_GetStartPhaseSeconds(void) { return 4; }
int PathFollower_GetCooldown2Seconds(void) { return 5; }
int PathFollower_GetCooldownSeconds(void) { return 5; }

void EnemyParam_ReleaseAux(void) {
    if (lbl_806D18C0 != 0) {
        MemoryManager_TimedFree(lbl_806D18C0);
    }
    lbl_806D18C0 = 0;
}

void *EnemyParam_GetAux(void) {
    if (lbl_806D18C0 == 0) {
        lbl_806D18C0 = Alloc(1);
    }
    return lbl_806D18C0;
}
