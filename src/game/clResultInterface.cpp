/* Constructs the menu input (game/types/clMenuInput.h), which an earlier header already declares. */
#define CLMENUINPUT_CONSTRUCTED
/* Deferred generation: definitions are in reverse target-address order. */
#include "game/types/clTimerDisp.h"
#include "game/ItemDisplay.h"
#include "game/singleton.h"
#include "game/types/clResultType01.h"
#include "game/RaceHudMethodsPrivate.h"
#include "game/MenuInputEnable.h"
clResultInterface::clResultInterface() : state(RESULT_NONE), child(0) {
    if (!MenuInput_Get()) {
        CreateHudInput();
    }
    if (MenuInput_Get()) {
        MenuInput_SetEnabled(1);
    }
    clButtonLamp_GetInstance();
    clButtonLamp_GetInstance()->SetEnabled(1);
    clButtonLamp_GetInstance()->SetStatus(1);
    FlashFx_GetInstance();
    ItemDisplay_GetOrCreate();
    g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
}
clResultInterface::~clResultInterface() {
    if (g_timerDisp) {
        delete g_timerDisp;
        g_timerDisp = 0;
    }
    SpriteHandle_TeardownHook();
    clButtonLamp_GetInstance()->SetStatus(0);
    clButtonLamp_Destroy();
    FlashFx_Destroy();
    ItemDisplay_Destroy();
}
void clResultInterface::Update() {
    if (MenuInput_Get()) {
        InputState *in = g_pInputState;
        CGameCoin_ProcessInput(SINGLETON_INSTANCE(in));
    }
    if (!done) {
        g_flashFx->Update();
        ItemDisplay_GetOrCreate()->Update();
        if (!child) {
            if (state == RESULT_NONE) {
                done = 1;
            } else {
                Enter(state);
            }
        }
        if (child) {
            if (!child->done) {
                child->Update();
            } else {
                Leave(state);
            }
        }
        if (HasEjectTask()) {
            if (child) {
                Leave(state);
            }
            state = RESULT_CARD_EJECT;
        }
        UpdateScenes();
        StatusOutput_Update(clButtonLamp_GetInstance());
    }
}
void clResultInterface::Draw() {
    if (!done) {
        g_flashFx->Draw();
        if (child && !child->done) {
            child->Draw();
        }
        ItemDisplay_GetOrCreate()->Draw();
        clTimerDisp *msg = g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
        msg->Draw();
        DrawScenes();
        for (int i = 0; i <= 7; ++i) {
            SpriteHandle_DrawSingleLayer(i);
            PreviewModel_RenderLayer(i);
        }
    }
}
