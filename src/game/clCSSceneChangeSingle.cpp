#include "game/FlowPanelMsg.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
/*
 * 0x8021ED88..0x8021F088: clCSSceneChangeSingle (vtable __vt__21clCSSceneChangeSingle, base
 * clSceneInterface __vt__16clSceneInterface). Shows one FlowPanel message, then drops
 * the local PCB role back to 0.
 */

void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/InputState.h"

#include "game/types/FlowPanel.h"

extern "C" {
#include "game/FlowPanel.h"
#include "game/clGame.h"
#include "game/clFlow.h"
#include "game/MenuInput.h"
}



#include "game/types/clSceneInterface.h"
#include "game/MenuInputEnable.h"

struct clCSSceneChangeSingle : clSceneInterface {
    /* state: shows one FlowPanel message, then is done */
    enum State {
        STATE_INTRO = 0,
        STATE_MESSAGE = 1,   /* until the panel has closed */
        STATE_OUTRO = 2,
        STATE_DONE = 3
    };
    int state;
    float xc;
    int x10;
    int x14;
    FlowPanel *panel;
    clCSSceneChangeSingle();
    ~clCSSceneChangeSingle();
    void Destroy();
    void Update();
    void Draw();
};

extern "C" clCSSceneChangeSingle *clCSSceneChangeSingle_Create(void) {
    return new clCSSceneChangeSingle;
}
inline clCSSceneChangeSingle::clCSSceneChangeSingle() {
    state = STATE_INTRO;
    xc = 0.0f;
    x10 = 0;
    x14 = 1;
    panel = 0;
    panel = new FlowPanel;
    if (MenuInput_Get()) {
        MenuInput_SetEnabled(1);
    }
}

void clCSSceneChangeSingle::Destroy() {
    delete this;
}

clCSSceneChangeSingle::~clCSSceneChangeSingle() {
    if (panel) {
        delete panel;
        panel = 0;
    }
    if (MenuInput_Get()) {
        MenuInput_SetEnabled(0);
    }
}

void clCSSceneChangeSingle::Update() {
    if (done == 1) {
        return;
    }
    if (state == STATE_DONE) {
        done = 1;
        return;
    }
    bool pressed = MenuInput_Get()->held == 1;
    switch (state) {
    case STATE_INTRO:
        clFlowKart_SetupTextLayout(panel, FLOWMSG_NO_CHALLENGER);
        panel->showBg = 0;
        state = STATE_MESSAGE;
        break;
    case STATE_MESSAGE:
        if (panel->state == FlowPanel::STATE_CLOSED) {
            state = STATE_OUTRO;
        }
        break;
    case STATE_OUTRO:
        state = STATE_DONE;
        g_continueAsBattleGuest = 0;
        SetLocalPcbRole(0);
        break;
    }
    if (panel) {
        panel->Update(pressed);
    }
}

void clCSSceneChangeSingle::Draw() {
    if (panel) {
        panel->Draw();
    }
}
