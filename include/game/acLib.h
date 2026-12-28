#ifndef GAME_ACLIB_H
#define GAME_ACLIB_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

int AcLib_Update(void);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct BootError;

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct BootError;

extern "C" {

void AcLib_DisableCoinInput(void);
void AcLib_Shutdown(void);

}

#endif /* GAME_ACLIB_H */
