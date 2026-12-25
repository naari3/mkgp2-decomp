/* clAttract tail of ZoneList; kept as a separate nondeferred unit so its
 * class action follows the area-family tables without changing text order. */
#include "game/types/size_t.h"
extern "C" struct clSceneInterface *clCSSceneAttract_Create(void);
void *operator new(size_t);
void operator delete(void*);
#include "game/types/clSceneInterface.h"

#include "game/types/clJobRunner.h"

struct clAttract : clJobRunner {
    clSceneInterface *task;
    clAttract() { task = clCSSceneAttract_Create(); }
    virtual int Update();
    virtual void Draw();
    virtual ~clAttract();
};

void clAttract::Draw() {
    if (task) {
        task->Draw();
    }
}

int clAttract::Update() {
    if (task) {
        if (task->done) {
            task->Destroy();
            task = 0;
        } else {
            task->Update();
        }
    }
    return -2;
}

clAttract::~clAttract() {
    if (task) {
        task->Destroy();
        task = 0;
    }
}

extern "C" clAttract *clAttract_Create(void) {
    return new clAttract;
}

