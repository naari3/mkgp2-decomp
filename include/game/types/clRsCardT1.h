#ifndef GAME_TYPES_CLRSCARDT1_H
#define GAME_TYPES_CLRSCARDT1_H
#include "game/types/clMnCardClasses.h"
#include "game/types/FlowPanel.h"

struct clRsCardT1 : clMnTaskInterface {
    // Finish is the vtable key in SceneRoleTransitions.cpp. The setup and
    // transition units retain their nondeferred/deferred generation modes.
    virtual void Finish();
    virtual ~clRsCardT1();
    virtual void Update();
    virtual void Draw();
    std::auto_ptr<FlowSceneList> list;
    std::auto_ptr<clIntCounter> fader;
    std::auto_ptr<FlowPanel> kart;
    int phase, error;
    clRsCardT1();
    void DrawError();
    void CheckErrors();
};
#endif
