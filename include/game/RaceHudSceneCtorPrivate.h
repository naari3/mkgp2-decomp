#ifndef GAME_RACEHUDSCENECTORPRIVATE_H
#define GAME_RACEHUDSCENECTORPRIVATE_H
#include "game/ItemDisplay.h"
#include "game/types/clButtonLamp.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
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
#include "game/types/clMenuInput.h"
#include "game/types/clTimerDisp.h"
extern "C" {
#include "game/types/operator_new.h"
struct FlashFx;
struct FlashFx *FlashFx_GetInstance(void);

#include "game/clFlowItem.h"
}
static inline void CreateHudInput() {
    new clMenuInput;
}
#endif
