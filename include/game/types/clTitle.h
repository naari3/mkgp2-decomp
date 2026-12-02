#ifndef GAME_TYPES_CLTITLE_H
#define GAME_TYPES_CLTITLE_H

/* One of the three game modes of GameMode_TitleSelect.cpp, which includes
 * this file after its helpers (input_state, DEMOPuts, ...). Every function
 * here goes to this file's own .text under -sym on. */

struct clTitle : clJobRunner {
    virtual ~clTitle() {}
    virtual int Update()
    {
        counter++;
        return counter > 180 ? -1 : -2;
    }
    virtual void Draw()
    {
        DEMOPuts(10, 10, 0, lbl_80328DC8);
    }
    int counter;
    clTitle() : counter(0) {}
};

extern "C" clTitle *GameMode_Title_Ctor(void)
{
    return new clTitle;
}

#endif
