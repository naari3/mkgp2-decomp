#ifndef GAME_TIMERDISP_H
#define GAME_TIMERDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void clTimerDisp_Draw(clTimerDisp *f);
void clTimerDisp_SetTime(clTimerDisp *, float);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TIMERDISP_H */
