#ifndef GAME_CLCSPARTSPLAYDEMO_H
#define GAME_CLCSPARTSPLAYDEMO_H

/* Functions of clCSScenePlayDemo.cpp that other units call. */

struct clCSPartsPlayDemo;

extern "C" {

/* demo: index into demoEntries (clCSScenePlayDemo.cpp) */
struct clCSPartsPlayDemo *clCSPartsPlayDemo_Create(int demo);

}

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
    clCSPartsPlayDemo(int demo) {
        done = 0;
        loader = new DemoRace(demo, 0);
        if (loader == 0) done = 1;
    }
};

#endif /* GAME_CLCSPARTSPLAYDEMO_H */
