#ifndef GAME_TYPES_CLMNCARDT00_H
#define GAME_TYPES_CLMNCARDT00_H

/* clMnCardT00: the card read / cleaning task (game/clMnCardT00.cpp);
 * game/clMnCardT0.cpp casts to it. */
#include "game/FlowScene.h"

#include "game/UISeHelpers.h"
struct clMnCardT00 : clMnCardT0Interface {
    enum State {
        STATE_OPEN,            /* open the yes / no prompt and start a cleaning */
        STATE_FADE_IN,
        STATE_CLEAN,           /* the choice while the cleaning runs (CleanCard) */
        STATE_FINISH_CLEANING, /* no or time-out: let the cleaning end */
        STATE_PING,            /* then ask whether a card is in the reader */
        STATE_CHOOSE_YES,      /* move the choice to yes (cursor 0), then resumeState */
        STATE_CHOOSE_NO,       /* move it to no (cursor 1), then resumeState */
        STATE_START_READ,
        STATE_READ,            /* read the card and handle its errors (ReadCard) */
        STATE_FINISH,
        STATE_CLOSE
    };
    clMnCardT00(int arg) : clMnCardT0Interface(arg), resumeState(STATE_CLEAN), retries(0), reading(0), flash(0) {
        state = 0; subState = 0; timer = g_cardMenuTimeouts[0] + 1;
    }
    virtual ~clMnCardT00();
    virtual void Finish(); virtual void Update(); virtual void Draw();
    void ReadCard(); void CleanCard();
    int resumeState, retries; unsigned char reading; char pad31[3]; int flash;
};

#endif /* GAME_TYPES_CLMNCARDT00_H */
