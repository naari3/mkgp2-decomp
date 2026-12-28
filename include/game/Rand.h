#ifndef GAME_RAND_H
#define GAME_RAND_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Rand15(void);
void Rand_SetSeedDebug(unsigned int seed);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void ReplayRandCursor_Reset(void);
int ReplayRandCursor_Advance(void *items, int count, int unused);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RAND_H */
