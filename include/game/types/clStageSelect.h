#ifndef GAME_TYPES_CLSTAGESELECT_H
#define GAME_TYPES_CLSTAGESELECT_H

/* One of the three game modes of GameMode_TitleSelect.cpp, which includes
 * this file after its helpers (input_state, DEMOPuts, ...). Every function
 * here goes to this file's own .text under -sym on. */

struct clStageSelect : clJobRunner {
    virtual ~clStageSelect() {}
    virtual int Update()
    {
        return -1;
    }
    virtual void Draw()
    {
        DEMOPuts(10, 10, 0, "SeqStageSelect");
    }
    int counter;
    clStageSelect() : counter(0) {}
};

extern "C" clStageSelect *GameMode_StageSelect_Ctor(void)
{
    return new clStageSelect;
}

#endif
