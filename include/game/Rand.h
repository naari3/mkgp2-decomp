#ifndef GAME_RAND_H
#define GAME_RAND_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Rand15(void);
void Rand_SetSeedDebug(unsigned int);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned int ReplayRandCursor_Advance(void* self, unsigned int bound);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RAND_H */
