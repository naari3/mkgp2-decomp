#ifndef GAME_TYPES_CLCSPARTS_PLAY_DEMO_H
#define GAME_TYPES_CLCSPARTS_PLAY_DEMO_H
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);
struct clCSSceneAttract {
    struct clTaskInterface {
        virtual ~clTaskInterface() {}
        virtual void Destroy();
        virtual void Update();
        virtual void Draw();
        virtual unsigned char Done();
    };
};
#include "game/types/DemoRace.h"
struct clCSPartsPlayDemo : clCSSceneAttract::clTaskInterface {
    virtual ~clCSPartsPlayDemo();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char Done();
    DemoRace *loader;
    unsigned char done;
    clCSPartsPlayDemo(void *desc) {
        done = 0;
        loader = new DemoRace(desc, 0);
        if (loader == 0) done = 1;
    }
};
#endif
