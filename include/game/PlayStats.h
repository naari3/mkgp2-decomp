#ifndef GAME_PLAYSTATS_H
#define GAME_PLAYSTATS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void PlayStats_AccumulatePlayTime(int);
void PlayStats_BeginPlaySession(void);
void PlayStats_IncCardRewrite(void);
void PlayStats_IncPlayCount(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PLAYSTATS_H */
