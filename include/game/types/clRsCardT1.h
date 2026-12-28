#ifndef GAME_TYPES_CLRSCARDT1_H
#define GAME_TYPES_CLRSCARDT1_H
#include "game/types/clMnCardClasses.h"
#include "game/types/FlowPanel.h"

/* The card print screen of the card setup scene (clRsCard.cpp). */
struct clRsCardT1 : clMnTaskInterface {
    /* Steps of the card print screen: wait for the card R/W to start, show
     * its progress and check for errors, wait for the card to come out, fade,
     * then tell the player when no plays are left. */
    enum Phase {
        PHASE_ERROR = -1,
        PHASE_WAIT_START = 0,
        PHASE_PRINT = 7,
        PHASE_WAIT_EJECT = 8,
        PHASE_FADE_OUT = 9,
        PHASE_CHECK_PLAYS = 10,
        PHASE_NO_PLAYS = 11,
        PHASE_CLOSE = 14
    };
    virtual ~clRsCardT1(); /* key function: the table is in clRsCard.cpp */
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<clMnTaskManager> list;
    std::auto_ptr<clIntCounter> fader;
    std::auto_ptr<FlowPanel> message;
    int phase, error;
    clRsCardT1();
    void DrawError();
    void CheckErrors();
    void SetError(int error);
};
#endif
