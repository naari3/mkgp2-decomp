#ifndef GAME_LUT_TRIG_H
#define GAME_LUT_TRIG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

float LUTTrig_SinDeg(float deg);
float LUTTrig_SinRad(float);
float LUTTrig_CosRad(float);
float LUTTrig_CosDeg(float deg);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LUT_TRIG_H */
