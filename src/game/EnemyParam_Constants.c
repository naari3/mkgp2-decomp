/* ---- EnemyParam_Constants.c ---- */
/* Constant getters of the enemy parameters. The slip scale (60, a percent)
 * scales the AI kart's drift slip in clEnemyRunInterface. */
extern const float lbl_806DA2C8;
extern char AI_CalcLapSpeedBonus_rodata_803A01C8[];

float EnemyParam_GetSlipScalePercent(void) { return lbl_806DA2C8; }
void *EnemyParam_GetKartSpeedScales(void) { return AI_CalcLapSpeedBonus_rodata_803A01C8; }
int EnemyParam_GetStartPhaseSeconds(void) { return 4; }
int PathFollower_GetCooldown2Seconds(void) { return 5; }
int PathFollower_GetCooldownSeconds(void) { return 5; }

/* ---- EnemyParam_ReleaseAux.c ---- */
#pragma push
#pragma exceptions on
extern void MemoryManager_TimedFree(void *p);
extern void *lbl_806D18C0;

void EnemyParam_ReleaseAux(void) {
    if (lbl_806D18C0 != 0) {
        MemoryManager_TimedFree(lbl_806D18C0);
    }
    lbl_806D18C0 = 0;
}
#pragma pop

/* ---- EnemyParam_GetAux.c ---- */
#pragma push
#pragma exceptions on
extern void *Alloc(int size);
extern void *lbl_806D18C0;

void *EnemyParam_GetAux(void) {
    if (lbl_806D18C0 == 0) {
        lbl_806D18C0 = Alloc(1);
    }
    return lbl_806D18C0;
}
#pragma pop
