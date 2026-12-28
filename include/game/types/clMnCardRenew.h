#ifndef GAME_TYPES_CLMNCARDRENEW_H
#define GAME_TYPES_CLMNCARDRENEW_H
/* The card-renew prompt (game/MnCardRenew.cpp, private parts in
 * game/MnCardRenewPrivate.h); the card setup flow
 * (game/clRsCard.cpp) creates one. */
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
    int resumeState;            /* 0x28: where ChooseYes / ChooseNo go back to */
    int mode;                   /* 0x2C: 1 = the card was not saved (eject after "no") */
    int delay;                  /* 0x30: frames STATE_RECEIPT_NOTICE holds its text */
    int coins;                  /* 0x34: the coin count last seen; a change restarts the timer */
    unsigned char first;        /* 0x38: 1 until the coin prompt has restarted the timer once */
    char pad39[3];
    int slot;                   /* 0x3C: CREDIT_SLOT_CARD_RENEW or _CARD_REWRITE */
    unsigned char readyShown;   /* 0x40: the choice already jumped to "yes" once */
    unsigned char creditReady;  /* 0x41: CreditReady() last frame */
    char pad42[2];
    int inputDelay;             /* 0x44: frames the button lamp stays lit after a press */
    CoinCounter *prompt;        /* 0x48: the coin prompt */
    ChoicePanel *choice;        /* 0x4C: the yes / no choice */
    FlowPanel *text;            /* 0x50: the message window */
    SpritePairOwner *mark;      /* 0x54: the prompt sprites (SpritePairOwner.h) */
    clMnCardRenew(int mode, int id);
    virtual ~clMnCardRenew();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
    void Create();
    void Eject();
    void ChooseNo();
    void ChooseYes();
    void Select();
    inline bool CreditReady();
};
#endif
