#ifndef GAME_CLFLOATCNTSCHEDULER_H
#define GAME_CLFLOATCNTSCHEDULER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Fraction_GetDigit(int value, int digit);
int TweenI_GetValue(clCounterInterface *fader);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
float Tween_GetValue(clCounterInterface *fader);
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLFLOATCNTSCHEDULER_H */
