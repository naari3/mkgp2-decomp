#ifndef GAME_YESNOCURSORUPDATE_PRIVATE_H
#define GAME_YESNOCURSORUPDATE_PRIVATE_H

#include "game/FlowScene.h"

extern "C" {
extern const float lbl_806DAB10;
extern const float lbl_806DAB18;
extern const float lbl_806DAB20;
extern const float lbl_806DAB54;
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
int TweenI_GetValue(clCounterInterface *fader);
}

#include "game/types/YesNoSpark.h"

/* TU-local declaration view: the undefined key keeps the existing __vt__9clCGameKP external. */
struct YesNoCursor : clMnTaskInterface {
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> timer;
    int layer;
    float x;
    float y;
    bool visible;
    virtual void _key2();
    ~YesNoCursor();
    virtual void Update();
    virtual void Draw();
};

#endif
