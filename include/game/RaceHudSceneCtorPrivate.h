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
#include "game/types/InputImpl.h"
#include "game/types/clTimerDisp.h"
extern "C" {
extern void *clMenuInput_data_803FDF28[],*clMenuInput_vtable_803FDF40[];
#include "game/MemoryManager_Alloc.h"
void FlashFx_GetInstance();

extern clTimerDisp *g_flowCardFader;
}
static inline void CreateHudInput() {
    InputImpl *p=(InputImpl *)Alloc(0x28);
    if(p) {
        p->vt=clMenuInput_data_803FDF28;
        g_pInputState=(InputState *)p;
        p->vt=clMenuInput_vtable_803FDF40;
        p->enabled=0; p->flag5=1; p->flag6=1;
        p->fields[0]=0; p->fields[1]=0; p->fields[2]=0; p->fields[3]=0;
        p->fields[4]=0; p->fields[5]=0; p->fields[6]=0; p->fields[7]=0;
    }
}
#endif
