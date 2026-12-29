#ifndef GAME_LUT_TRIG_H
#define GAME_LUT_TRIG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

float LUTTrig_SinDeg(float angle);
float LUTTrig_SinRad(float angle);
float LUTTrig_CosRad(float angle);
float LUTTrig_CosDeg(float angle);

}

#endif /* GAME_LUT_TRIG_H */
