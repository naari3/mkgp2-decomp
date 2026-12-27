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
    std::auto_ptr<FlowSceneList> list;
    FlowSceneHost();
};
struct RaceHudScene : clSceneInterface, FlowSceneHost {
    int position,state;
    RaceHudScene();
    virtual ~RaceHudScene();
};
#include "game/types/InputState.h"
#include "game/types/clTimerDisp.h"
extern "C" {
#include "game/MemoryManager_Alloc.h"
struct FlashFx;
struct FlashFx *FlashFx_GetInstance(void);

#include "game/clFlowItem.h"
}
static inline void CreateHudInput() {
    new clMenuInput;
}
#endif
