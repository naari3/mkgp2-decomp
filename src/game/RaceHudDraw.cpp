/* Deferred generation: definitions are in reverse target-address order. */
#include "game/types/clTimerDisp.h"
#include "game/ItemDisplay.h"
#include "game/singleton.h"
#include "game/types/clResultType01.h"
#include "game/RaceHudMethodsPrivate.h"
#include "game/MenuInputEnable.h"
clResultInterface::clResultInterface() : state(RESULT_NONE), child(0) {
    if (!MenuInput_Get()) CreateHudInput();
    if (MenuInput_Get()) {
        MenuInput_SetEnabled(1);
    }
    clButtonLamp_GetInstance();
    clButtonLamp_GetInstance()->SetEnabled(1);
    clButtonLamp_GetInstance()->SetStatus(1);
    FlashFx_GetInstance();
    ItemDisplay_GetOrCreate();
    g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}
clResultInterface::~clResultInterface() {
    if (g_flowCardFader) {
        delete g_flowCardFader;
        g_flowCardFader = 0;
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
    if (!this->done) {
        g_flashFx->Update();
        ItemDisplay_GetOrCreate()->Update();
        if (!this->child) {
            if (this->state == RESULT_NONE)
                this->done = 1;
            else
                this->Enter(this->state);
        }
        if (this->child) {
            if (!this->child->done)
                this->child->Update();
            else
                this->Leave(this->state);
        }
        if (HasEjectTask()) {
            if (this->child) this->Leave(this->state);
            this->state = RESULT_CARD_EJECT;
        }
        UpdateScenes();
        StatusOutput_Update(clButtonLamp_GetInstance());
    }
}
void clResultInterface::Draw() {
    if (!this->done) {
        g_flashFx->Draw();
        if (this->child && !this->child->done) this->child->Draw();
        ItemDisplay_GetOrCreate()->Draw();
        clTimerDisp *msg = g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
        msg->Draw();
        DrawScenes();
        for (int i = 0; i <= 7; ++i) {
            SpriteHandle_DrawSingleLayer(i);
            PreviewModel_RenderLayer(i);
        }
    }
}
