#ifndef GAME_CLRACECOUNTNUM_H
#define GAME_CLRACECOUNTNUM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clCTaskInterface;

extern "C" {

struct clCTaskInterface *clRaceCountNum_Create(int kind, int layer, int id);
void clRaceCountNum_Load(void);
void clRaceCountNum_Unload(void);

}

#include "game/types/clYTaskInterface.h"

#endif /* GAME_CLRACECOUNTNUM_H */
