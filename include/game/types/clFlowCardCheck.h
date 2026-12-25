#ifndef GAME_TYPES_CLFLOWCARDCHECK_H
#define GAME_TYPES_CLFLOWCARDCHECK_H

#include "game/types/clFlowProcess.h"

/* Declare before including (each user already does): clFlowCCInterface, SpritePairOwner */

class clFlowCardCheck : public clFlowProcess {
public:
    /* Steps: open the first page, let the player page through until the
     * pedal, the accelerator or the timer ends it, then return FLOW_CLASS. */
    enum State {
        STATE_START = 0,
        STATE_OPEN = 1,
        STATE_BROWSE = 2,
        STATE_EXIT = 3
    };
    /* The pages, in the order the lever steps through them ("%d/8"). */
    enum Page {
        PAGE_DATE = 0,
        PAGE_ITEM = 1,
        PAGE_CHARA_1 = 2,
        PAGE_CHARA_2 = 3,
        PAGE_GP_50 = 4,
        PAGE_GP_100 = 5,
        PAGE_GP_150 = 6,
        PAGE_BATTLE = 7,
        PAGE_COUNT = 8
    };
    unsigned char stickLatch;
    int page;
    int prevPage;
    int timer;
    int state;
    float timeLeft;
    int result;
    SpritePairOwner *indicator;
    clFlowCCInterface *pages[PAGE_COUNT];

    clFlowCardCheck();
    virtual ~clFlowCardCheck();
    virtual int Update();
    virtual void Draw();
};

#endif /* GAME_TYPES_CLFLOWCARDCHECK_H */
