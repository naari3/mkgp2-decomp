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
extern InputState *g_pInputState;
extern clTimerDisp *g_flowCardFader;
#include "game/UISeHelpers.h"
extern const char *g_noCardWarningText[][3];
#include "game/BootDispatcher.h"
void clTimerDisp_SetTime(clTimerDisp *wnd, float t);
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
    int kind;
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
    clMnCardT01(int);
    virtual ~clMnCardT01();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void FadeIn();
    void FadeOut();
    void Select();
};
#endif
