#ifndef GAME_TYPES_CLCSPARTS_PLAY_DEMO_H
#define GAME_TYPES_CLCSPARTS_PLAY_DEMO_H
#include "game/types/size_t.h"
#include "game/types/clCSSceneAttract.h"
#include "game/types/DemoRace.h"
struct clCSPartsPlayDemo : clCSSceneAttract::clTaskInterface {
    virtual ~clCSPartsPlayDemo();
    virtual void Release();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsDone();
    DemoRace *loader;
    unsigned char done;
    clCSPartsPlayDemo(void *desc) {
        done = 0;
        loader = new DemoRace(desc, 0);
        if (loader == 0) done = 1;
    }
};
#endif
