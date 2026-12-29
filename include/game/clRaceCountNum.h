#ifndef GAME_CLRACECOUNTNUM_H
#define GAME_CLRACECOUNTNUM_H

struct clCTaskInterface;

struct clCTaskInterface *clRaceCountNum_Create(int kind, int layer, int id);
void clRaceCountNum_Load(void);
void clRaceCountNum_Unload(void);
extern "C" {


}

#include "game/types/clYTaskInterface.h"

#endif /* GAME_CLRACECOUNTNUM_H */
