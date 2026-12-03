#ifndef GAME_TYPES_CLRSCARDT1_H
#define GAME_TYPES_CLRSCARDT1_H
#include "game/types/clMnCardClasses.h"
#include "game/types/FlowPanel.h"

struct clRsCardT1 : clMnTaskInterface {
    // Finish is the __vt__9clCGameKP key in SceneRoleTransitions.cpp. The setup and
    // transition units retain their nondeferred/deferred generation modes.
    virtual void Finish();
    virtual ~clRsCardT1();
    virtual void Update();
    virtual void Draw();
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> fader;
    VHolder<FlowPanel> kart;
    int phase, error;
    clRsCardT1();
    void DrawError();
    void CheckErrors();
};
#endif
