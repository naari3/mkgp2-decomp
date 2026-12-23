#ifndef GAME_CLINPUTJAMMA_H
#define GAME_CLINPUTJAMMA_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned short g_jvsOperatorBits[16];

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void JvsInput_SetAccelCalibration(int);
void JvsInput_SetBrakeCalibration(int);
void JvsInput_SetSteeringCalibration(int);

#ifdef __cplusplus
}
#endif
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLINPUTJAMMA_H */
