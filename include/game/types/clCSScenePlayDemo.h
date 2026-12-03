#ifndef GAME_TYPES_CLCSSCENEPLAYDEMO_H
#define GAME_TYPES_CLCSSCENEPLAYDEMO_H
#include "game/types/clSceneInterface.h"
#include "game/types/size_t.h"
#include "game/types/DemoRace.h"
void *operator new(size_t);
void operator delete(void *);
struct clCSScenePlayDemo : clSceneInterface {
    virtual ~clCSScenePlayDemo();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void PrintClassName();
    DemoRace *loader;
    clCSScenePlayDemo(void *desc, void *arg) {
        done = 0;
        loader = new DemoRace(desc, (int)arg);
        if (loader == 0) done = 1;
    }
};
#endif
