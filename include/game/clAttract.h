#ifndef GAME_CLATTRACT_H
#define GAME_CLATTRACT_H

/* The attract mode job (clAttract.cpp), which the title step of the flow
 * (clFlowTitle) runs until a player joins. */
struct clJobRunner;
clJobRunner *clAttract_Create();

#endif /* GAME_CLATTRACT_H */
