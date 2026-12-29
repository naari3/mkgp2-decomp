#ifndef GAME_TYPES_CLTITLE_H
#define GAME_TYPES_CLTITLE_H

#include "game/types/clJobRunner.h"
#include "dolphin/demo/DEMOPuts.h"

/* One of the three game modes of main.cpp, which includes
 * this file after its helpers (input_state, DEMOPuts, ...). Every function
 * here goes to this file's own .text under -sym on. */

struct clTitle : clJobRunner {
    virtual ~clTitle() {}
    virtual int Update()
    {
        counter++;
        return counter > 180 ? -1 : FLOWJUMP_STAY;
    }
    virtual void Draw()
    {
        DEMOPuts(10, 10, 0, "SeqTitle");
    }
    int counter;
    clTitle() : counter(0) {}
};

extern "C" clJobRunner *GameMode_Title_Ctor(void)
{
    return new clTitle;
}

#endif
