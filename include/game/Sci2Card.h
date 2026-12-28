#ifndef GAME_SCI2CARD_H
#define GAME_SCI2CARD_H

#include "game/types/Sci2Card.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Sci2Card;

extern "C" {

struct Sci2Card *Sci2Card_Singleton_Get(void);
/* BootDispatcher's call leaves 0 in r3, as if the function took an int */
struct Sci2Card *Sci2Card_Singleton_GetOrCreate(int unused);
void Sci2Card_Shutdown(void);


}

#endif /* GAME_SCI2CARD_H */
