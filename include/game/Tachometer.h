#ifndef GAME_TACHOMETER_H
#define GAME_TACHOMETER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void Tachometer_Destroy(void);
void Tachometer_Init(void);
void Tachometer_RenderDigits(void);
void Tachometer_SetDisplaySpeedRef(float v);
void Tachometer_SetMaxSpeedRef(float v);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TACHOMETER_H */
