#ifndef GAME_ENEMYPARAMAUX_H
#define GAME_ENEMYPARAMAUX_H

/* An empty class: the instance is made and deleted, nothing reads it. */
class EnemyParamAux {};

extern "C" {

float *EnemyParam_GetKartSpeedScales(void);
int PathFollower_GetCooldown2Seconds(void);
int PathFollower_GetCooldownSeconds(void);
EnemyParamAux *EnemyParam_GetAux(void);
void EnemyParam_ReleaseAux(void);
float EnemyParam_GetSlipScalePercent(void);
int EnemyParam_GetStartPhaseSeconds(void);

}

#endif /* GAME_ENEMYPARAMAUX_H */
