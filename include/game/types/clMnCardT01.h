#ifndef GAME_TYPES_CLMNCARDT01_H
#define GAME_TYPES_CLMNCARDT01_H

#include "game/ChoicePanel.h"
#include "game/types/clMnCardClasses.h"
#include "game/TexMgr.h"
#include "game/singleton.h"
#include "game/types/clTimerDisp.h"

#include "game/types/CoinCounter.h"

#include "game/types/FlowPanel.h"

#include "game/types/SpritePairOwner.h"

struct ChoicePanel;

extern "C" {
#include "game/MenuInput.h"
#include "game/clFlowItem.h"
#include "game/UISeHelpers.h"
extern const char *g_noCardWarningText[][3];
#include "game/BootDispatcher.h"
void CreditHud_SetActiveSlot(int mode);

void SpritePairOwner_dtor(SpritePairOwner *p, int flag);

void SpritePairOwner_Reset(SpritePairOwner *p);
void SpritePairOwner_Tick(SpritePairOwner *p);
}

#include "game/types/CoinPromptHolder.h"

#include "game/types/ChoicePanel.h"

static inline clTimerDisp *ItemMsg_Get() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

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
    unsigned char creditOnly; char pad2D[3];
    int retries;
    TextManager *texts;
    int coins;
    unsigned char creditOnlyShown; char pad3D[3];
    int lightTimer;
    CoinCounter *counter;
    ChoicePanel *detail;
    std::auto_ptr<FlowPanel> window;
    CoinPromptHolder prompt;
    clMnCardT01(int id);
    virtual ~clMnCardT01();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void ChooseNo();
    void ChooseYes();
    void Select();
};
#endif
