#ifndef GAME_ENEMYPARAMAUX_H
#define GAME_ENEMYPARAMAUX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

float *EnemyParam_GetKartSpeedScales(void);
int PathFollower_GetCooldown2Seconds(void);
int PathFollower_GetCooldownSeconds(void);
void *EnemyParam_GetAux(void);
void EnemyParam_ReleaseAux(void);
float EnemyParam_GetSlipScalePercent(void);
int EnemyParam_GetStartPhaseSeconds(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENEMYPARAMAUX_H */
