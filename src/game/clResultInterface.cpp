/* Deferred generation: definitions are in reverse target-address order. */
#include "game/types/clTimerDisp.h"
#include "game/ItemDisplay.h"
#include "game/singleton.h"
#include "game/types/clResultType01.h"
#include "game/types/clMenuInput.h"
#include "game/singleton/TimerDisp.h"
#include "game/types/FlashFx.h"
#include "game/SpriteHandle.h"
#include "game/PreviewModel.h"
#include "game/types/operator_new.h"
#include "game/types/clButtonLamp.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/clFlowItem.h"

struct FlowSceneHost {
    virtual ~FlowSceneHost();
    virtual void HostUpdate()=0;
    virtual void HostDraw()=0;
    std::auto_ptr<clMnTaskManager> list;
    FlowSceneHost();
};
struct RaceHudScene : clSceneInterface, FlowSceneHost {
    int position,state;
    RaceHudScene();
    virtual ~RaceHudScene();
};
static inline void CreateHudInput() {
    new clMenuInput;
}

clResultInterface::clResultInterface() : state(RESULT_NONE), child(0) {
    if (!teSingleton<clMenuInput>::GetInstance()) {
        CreateHudInput();
    }
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    clButtonLamp::GetInstance();
    clButtonLamp::GetInstance()->SetEnabled(1);
    clButtonLamp::GetInstance()->SetStatus(1);
    FlashFx_GetInstance();
    ItemDisplay_GetOrCreate();
    g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
}
clResultInterface::~clResultInterface() {
    TimerDisp_Destroy();
    SpriteHandle_TeardownHook();
    clButtonLamp::GetInstance()->SetStatus(0);
    clButtonLamp::Destroy();
    FlashFx_Destroy();
    ItemDisplay_Destroy();
}
/* Runs the current child scene, entering the next one from Leave's choice;
 * a card eject request cuts in and takes over (RESULT_CARD_EJECT). */
void clResultInterface::Update() {
    if (teSingleton<clMenuInput>::GetInstance()) {
        SINGLETON_INSTANCE(teSingleton<clMenuInput>::ms_instance)->ProcessInput();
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
        clButtonLamp::GetInstance()->Update();
    }
}
/* The backdrop, the current result scene, the item roulette, the timer,
 * the queued scenes, then sprites and models layer by layer. */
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
