#ifndef GAME_TYPES_CLSTAGESELECT_H
#define GAME_TYPES_CLSTAGESELECT_H

#include "game/types/clJobRunner.h"
#include "dolphin/demo/DEMOPuts.h"

/* One of the three game modes of main.cpp, which includes
 * this file after its helpers (input_state, DEMOPuts, ...). Every function
 * here goes to this file's own .text under -sym on. */

struct clStageSelect : clJobRunner {
    virtual ~clStageSelect() {}
    virtual int Update()
    {
        return FLOWJUMP_NEXT;
    }
    virtual void Draw()
    {
        DEMOPuts(10, 10, 0, "SeqStageSelect");
    }
    int counter;
    clStageSelect() : counter(0) {}
};

extern "C" clJobRunner *GameMode_StageSelect_Ctor(void)
{
    return new clStageSelect;
}

#endif
