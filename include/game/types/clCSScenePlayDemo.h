#ifndef GAME_TYPES_CLCSSCENEPLAYDEMO_H
#define GAME_TYPES_CLCSSCENEPLAYDEMO_H

#include "game/types/clSceneInterface.h"
#include "game/types/size_t.h"
#include "game/types/DemoRace.h"
#include "game/types/operator_new.h"

extern "C++" {
}
struct clCSScenePlayDemo : clSceneInterface {
    virtual ~clCSScenePlayDemo();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    DemoRace *loader;
    clCSScenePlayDemo(int demo, int record) {
        done = 0;
        loader = new DemoRace(demo, record);
        if (loader == 0) done = 1;
    }
};
#endif
