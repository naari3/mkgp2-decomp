#ifndef GAME_CLMNCARDT00_H
#define GAME_CLMNCARDT00_H

/* clMnCardT00.cpp: the function other units call to make the task. */

struct clMnCardT00;

extern "C" {

struct clMnCardT00 *clMnCardT00_Create(int id);

}

#include "game/FlowScene.h"

#include "game/UISeHelpers.h"
/* clMnCardT00: the card menu's insert / read task (game/clMnCardT00.cpp);
 * game/clMnCardT0.cpp casts to it. */
struct clMnCardT00 : clMnCardT0Interface {
    enum State {
        STATE_DONE = -1,       /* closed, or given up on a link / device error */
        STATE_OPEN,            /* open the yes / no prompt and tell the reader to take in a card */
        STATE_FADE_IN,
        STATE_INSERT,          /* the choice while the reader waits for the card (InsertCard) */
        STATE_FINISH_INSERT,   /* no or time-out: let the insert command end */
        STATE_CANCEL,          /* then stop the wait and see whether a card got in */
        STATE_CHOOSE_YES,      /* move the choice to yes (cursor 0), then resumeState */
        STATE_CHOOSE_NO,       /* move it to no (cursor 1), then resumeState */
        STATE_START_READ,
        STATE_READ,            /* read the card and handle its errors (ReadCard) */
        STATE_FINISH,
        STATE_CLOSE
    };
    /* subState while reading (ReadCard). */
    enum ReadStep {
        READ_WAIT,             /* the read command runs */
        READ_CHECK,            /* look at its result */
        READ_SHOW_ERROR,       /* the error popup, then eject the card */
        READ_EJECT,
        READ_TAKE_CARD,        /* "Take card.", then retry or give up */
        READ_RETRY,            /* back to the insert command and the prompt */
        READ_OK,
        READ_END
    };
    clMnCardT00(int id) : clMnCardT0Interface(id), resumeState(STATE_INSERT), retries(0), reading(0), flash(0) {
        state = STATE_OPEN; subState = READ_WAIT; timer = g_cardMenuTimeouts[0] + 1;
    }
    virtual ~clMnCardT00();
    virtual void Finish(); virtual void Update(); virtual void Draw();
    void ReadCard(); void InsertCard();
    int resumeState, retries; unsigned char reading; char pad31[3]; int flash;
};

#endif /* GAME_CLMNCARDT00_H */
