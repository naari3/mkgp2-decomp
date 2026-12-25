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
extern void *teSingleton_clMenuInput_vtable_803FDF28[],*clMenuInput_vtable_803FDF40[];
#include "game/MemoryManager_Alloc.h"
void FlashFx_GetInstance();

#include "game/clFlowItem.h"
}
static inline void CreateHudInput() {
    InputState *p = (InputState *)Alloc(0x28);
    if(p) {
        *(void **)p = teSingleton_clMenuInput_vtable_803FDF28;
        g_pInputState = p;
        *(void **)p = clMenuInput_vtable_803FDF40;
        p->enabled=0; p->flag5=1; p->armed = 1;
        p->notch = 0; p->idleTimer = 0; p->cooldown = 0; p->dir = INPUT_STEP_NONE;
        p->held = 0; p->edge = 0; p->buttons = 0; p->prevButtons = 0;
    }
}
#endif
