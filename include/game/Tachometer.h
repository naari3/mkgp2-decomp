#ifndef GAME_TACHOMETER_H
#define GAME_TACHOMETER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Tachometer_Destroy(void);
int Tachometer_Init(void);
int Tachometer_RenderDigits(void);
int Tachometer_SetCoinCount(int count);
int Tachometer_SetDisplaySpeedRef(float v);
int Tachometer_SetMaxSpeedRef(float v);
int Tachometer_UpdateDisplaySpeed(float speed, float maxSpeed);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TACHOMETER_H */
