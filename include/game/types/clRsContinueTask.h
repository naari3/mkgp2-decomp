#ifndef GAME_TYPES_CLRSCONTINUETASK_H
#define GAME_TYPES_CLRSCONTINUETASK_H
#include "game/ContinueScene_private.h"
#include "game/types/clMnCardClasses.h"

// The task of the continue screen (RsContinue00.cpp). The destructor is
// its key function.
struct clRsContinueTask : clMnCardT0Interface {
    /* state: Update's steps of the grand prix continue prompt (6 is not
     * used; clRsContinueTaskBT has the battle version) */
    enum State {
        STATE_INIT = 0,
        STATE_FADE_IN = 1,
        STATE_SELECT = 2,       /* Select: continue or quit */
        STATE_CANCEL = 3,       /* Cancel */
        STATE_CONFIRM = 4,      /* Confirm */
        STATE_COIN_COUNT = 5,   /* Continue without enough credit: the "N more coins" panel */
        STATE_CLOSE = 7,
        STATE_FINISH = 8        /* until the list and the panel are closed */
    };
    virtual ~clRsContinueTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    int retries;
    int coins;
    unsigned char creditReady;
    unsigned char started;
    unsigned char align32[2];
    CoinCounter *counter;
    ChoicePanel *detail;
    std::auto_ptr<SpritePairOwner> prompt;
    clRsContinueTask(int id);
    void Select();
    void Confirm();
    void Cancel();
};
#endif
