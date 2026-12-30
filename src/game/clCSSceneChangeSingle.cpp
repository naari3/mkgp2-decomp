/* clCSSceneChangeSingle (vtable __vt__21clCSSceneChangeSingle, base
 * clSceneInterface __vt__16clSceneInterface). After a battle nobody else goes
 * on with: shows the "no challenger" message, then drops the local PCB role
 * back to 0, so the game goes on alone. */
#include "game/clCSSceneChangeSingle.h"
#include "game/FlowPanelMsg.h"
#include "game/types/operator_new.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/types/FlowPanel.h"
#include "game/types/clSceneInterface.h"
#include "game/clGame.h"
#include "game/clFlow.h"
#include "game/types/teSingleton.h"
#include "game/SafeDelete.h"

struct clCSSceneChangeSingle : clSceneInterface {
    /* state: shows one FlowPanel message, then is done */
    enum State {
        STATE_INTRO = 0,
        STATE_MESSAGE = 1,   /* until the panel has closed */
        STATE_OUTRO = 2,
        STATE_DONE = 3
    };
    int state;
    /* unusedC..14: written by the constructor, never read */
    float unusedC;
    int unused10;
    int unused14;
    FlowPanel *panel;
    clCSSceneChangeSingle();
    ~clCSSceneChangeSingle();
    void Destroy();
    void Update();
    void Draw();
};

clSceneInterface *clCSSceneChangeSingle_Create(void) { return new clCSSceneChangeSingle; }
/* Starts with the intro and its panel, the menu input on again. */
inline clCSSceneChangeSingle::clCSSceneChangeSingle() {
    state = STATE_INTRO;
    unusedC = 0.0f;
    unused10 = 0;
    unused14 = 1;
    panel = 0;
    panel = new FlowPanel;
    MenuInput_Enable();
}

void clCSSceneChangeSingle::Destroy() { delete this; }

clCSSceneChangeSingle::~clCSSceneChangeSingle() {
    SAFE_DELETE(panel);
    MenuInput_Disable();
}

/* Shows the "no challenger" message; once it is closed the cabinet leaves
 * the versus group (role 0) and carries on as a single player. */
void clCSSceneChangeSingle::Update() {
    if (done == 1) {
        return;
    }
    if (state == STATE_DONE) {
        done = 1;
        return;
    }
    bool pressed = teSingleton<clMenuInput>::GetInstance()->command == MENUCMD_DECIDE;
    switch (state) {
    case STATE_INTRO:
        panel->SetLayout(FLOWMSG_NO_CHALLENGER);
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
        SetLocalPcbRole(PCBROLE_NONE);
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
