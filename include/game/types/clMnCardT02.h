#ifndef GAME_TYPES_CLMNCARDT02_H
#define GAME_TYPES_CLMNCARDT02_H
#include "game/types/clMnCardClasses.h"
/* The card menu's renew screen (clMnCardT02.cpp). */
struct clMnCardT02 : clMnCardT0Interface {
    /* The same steps as clMnCardRenew's (game/types/clMnCardRenew.h) with
     * popups: renew or rewrite the card in the reader, or eject it. */
    enum State {
        STATE_CLOSED = -1,    /* finished, or given up on a link / device error */
        STATE_INTRO,
        STATE_INTRO_WAIT,
        STATE_NO_NEW_CARD, /* the dispenser has no new card: say so and eject */
        STATE_OPEN_CHOICE,
        STATE_START,
        STATE_MAIN,           /* the yes / no choice (Select) */
        STATE_CHOOSE_YES,     /* move the choice to yes (cursor 0), then resumeState */
        STATE_CHOOSE_NO,      /* move it to no (cursor 1); a time-out goes this way */
        STATE_EJECT,
        STATE_SAVE,
        STATE_FINISH,
        STATE_CLOSE
    };
    /* subState in STATE_EJECT (Eject) and STATE_SAVE (Save). */
    enum Step {
        STEP_EJECT_START,     /* once no popup is up: "Take card." and eject */
        STEP_EJECTING,
        STEP_EJECTED,         /* until a press or the fade */
        STEP_EJECT_POPUP,     /* the popup closes */
        STEP_SAVE_START,      /* once no popup is up: rewrite the card */
        STEP_SAVING,
        STEP_SAVED,           /* until a press or the fade */
        STEP_END,
        STEP_FINISHED
    };
    virtual ~clMnCardT02();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void Save();
    void Eject();
    void Select();
    int resumeState;
    int mode; /* 1: the card was not saved (the "not saved" prompts); clMnCardT0 passes 0 */
    int waitTimer, coins;
    unsigned char firstTry;
    int slot;
    unsigned char readyShown, creditReady;
    int lightTimer;
    clMnCardT02(int mode, int id);
    unsigned char CardCreditReady();
};
#endif
