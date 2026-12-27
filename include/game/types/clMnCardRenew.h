#ifndef GAME_TYPES_CLMNCARDRENEW_H
#define GAME_TYPES_CLMNCARDRENEW_H
/* The card-renew prompt (game/CardCreditFlow.cpp, private parts in
 * game/CardCreditFlowPrivate.h); the card setup flow
 * (game/CardSetupFlowDraw.cpp) creates one. */
#include "game/FlowScene.h"
struct CoinCounter; struct ChoicePanel; struct FlowPanel; struct SpritePairOwner;
struct clMnCardRenew : clMnCardT0Interface {
    /* state: the "SCN_*" debug names where the Update case prints one. */
    enum State {
        STATE_INTRO,          /* the renew (or rewrite) explanation */
        STATE_INTRO_WAIT,
        STATE_RECEIPT_NOTICE, /* the receipt test is on: say so and eject */
        STATE_OPEN_CHOICE,
        STATE_START,          /* SCN_START */
        STATE_MAIN,           /* SCN_MAIN: the yes / no choice */
        STATE_CHOOSE_YES,     /* move the choice to yes (cursor 0), then resumeState */
        STATE_CHOOSE_NO,      /* move it to no (cursor 1); a time-out goes this way */
        STATE_WAIT_PROMPT,
        STATE_EJECT,          /* SCN_EJECT */
        STATE_CREATE,         /* SCN_CREATE */
        STATE_FINISH,         /* SCN_FINISH */
        STATE_CLOSE,
        STATE_DONE = -1
    };
    /* subState of the eject and create steps (one numbering for both). */
    enum Sub {
        SUB_EJECT_START,  /* show "take your card" and start the eject */
        SUB_EJECTING,
        SUB_EJECT_FADE,
        SUB_EJECT_CLOSE,  /* wait for the text to close */
        SUB_SAVE_START,   /* start the card write */
        SUB_SAVING,
        SUB_SAVE_FADE,
        SUB_FINISH,
        SUB_FINISHED
    };
    int resumeState,mode,delay,coins;
    unsigned char first; char pad39[3]; int slot;
    unsigned char readyShown,creditReady; char pad42[2]; int inputDelay;
    CoinCounter *prompt; ChoicePanel *choice; FlowPanel *text; SpritePairOwner *mark;
    clMnCardRenew(int mode,int id);
    virtual ~clMnCardRenew();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void Create();
    void Eject();
    void ChooseNo();
    void ChooseYes();
    void Select();
};
#endif
