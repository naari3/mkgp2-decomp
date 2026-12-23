#ifndef GAME_LUT_TRIG_H
#define GAME_LUT_TRIG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

float Cosf_LUT_Wrap(float deg);
float LUT_Cosine(float);
float LUT_Sine(float);
float Sinf_LUT_Wrap(float deg);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LUT_TRIG_H */
