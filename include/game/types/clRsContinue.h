#ifndef GAME_TYPES_CLRSCONTINUE_H
#define GAME_TYPES_CLRSCONTINUE_H
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
struct clRsContinue : clSceneInterface {
    /* route: the scene Start creates for it, as each Start case shows. */
    enum Route {
        ROUTE_NEXT_RACE = 4,     /* clCSSceneNextRaceGP / BT */
        ROUTE_CONTINUE = 5,      /* clRsContinue00, the continue prompt */
        ROUTE_CHANGE_SINGLE = 6, /* clCSSceneChangeSingle (battle) */
        ROUTE_CARD = 7,          /* clRsCard */
        ROUTE_FADE_OUT = 10      /* no scene: fade out, then done */
    };
    clSceneInterface *child;
    int route;
    std::auto_ptr<clMnTaskManager> list;
    std::auto_ptr<clIntCounter> fader;
    clRsContinue();
    virtual ~clRsContinue();
    virtual void Destroy() = 0;
    virtual void Update();
    virtual void Draw();
    virtual void Start(int) = 0;
    virtual void Finish(int) = 0;
};
struct clRsContinueBT : clRsContinue {
    clRsContinueBT();
    virtual ~clRsContinueBT();
    virtual void Destroy();
    virtual void Start(int);
    virtual void Finish(int);
};
struct clRsContinueTA : clRsContinue {
    clRsContinueTA();
    virtual ~clRsContinueTA();
    virtual void Destroy();
    virtual void Start(int);
    virtual void Finish(int);
};
struct clRsContinueGP : clRsContinue {
    clRsContinueGP();
    virtual ~clRsContinueGP();
    virtual void Destroy();
    virtual void Start(int);
    virtual void Finish(int);
};
#endif
