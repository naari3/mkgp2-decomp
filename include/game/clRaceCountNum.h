#ifndef GAME_CLRACECOUNTNUM_H
#define GAME_CLRACECOUNTNUM_H
#include "game/types/clYTaskInterface.h"

struct clCTaskInterface;

struct clCTaskInterface *clRaceCountNum_Create(int number, int layer, int id);
void clRaceCountNum_Load(void);
void clRaceCountNum_Unload(void);

#endif /* GAME_CLRACECOUNTNUM_H */
