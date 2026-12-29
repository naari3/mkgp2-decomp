#ifndef GAME_CLMNCARDT01_H
#define GAME_CLMNCARDT01_H

/* clMnCardT01.cpp: the function other units call to make the task. */

struct clMnCardT01;

extern "C" {

clMnCardT01 *clMnCardT01_Create(int id);

}

#include "game/ChoicePanel.h"
#include "game/types/clMnCardClasses.h"
#include "game/types/TextManager.h"
#include "game/types/clTimerDisp.h"
#include "game/types/CoinCounter.h"
#include "game/types/FlowPanel.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clMenuInput.h"
#include "game/types/ChoicePanel.h"
#include "game/singleton/TimerDisp.h"

struct ChoicePanel;

extern "C" {
extern const char *g_noCardWarningText[][3];
void CreditHud_SetActiveSlot(int slot);

}

extern "C++" {
#include <memory>
}

/* The card menu's buy screen (clMnCardT01.cpp). */
struct clMnCardT01 : clMnCardT0Interface {
    /* Buy a card: yes writes a new one (card_save_trigger(0)). */
    enum State {
        STATE_CLOSED = -1, /* finished, or given up on a link / device error */
        STATE_OPEN,
        STATE_FADE_IN,
        STATE_MAIN,        /* the yes / no choice (Select) */
        STATE_CHOOSE_YES,  /* move the choice to yes (cursor 0), then resumeState */
        STATE_CHOOSE_NO,   /* move it to no (cursor 1); a time-out goes this way */
        STATE_WAIT_PROMPT, /* the coin prompt is up */
        STATE_SAVE,        /* write the new card */
        STATE_FINISH,
        STATE_DONE
    };
    /* subState while saving (STATE_SAVE). */
    enum SaveStep {
        SAVE_WRITE = 1,    /* write the card */
        SAVE_SHOW_ITEM,    /* the item message, until a press or the fade */
        SAVE_WAIT_POPUP
    };
    int resumeState;
    unsigned char creditReady;
    int retries;
    TextManager *texts;
    int coins;
    unsigned char readyShown;
    int lightTimer;
    CoinCounter *counter;
    ChoicePanel *detail;
    std::auto_ptr<FlowPanel> window;
    std::auto_ptr<SpritePairOwner> prompt;
    clMnCardT01(int id);
    virtual ~clMnCardT01();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void ChooseNo();
    void ChooseYes();
    void Select();
    void StepSaveFade(clMenuInput *input);
};

#endif /* GAME_CLMNCARDT01_H */
