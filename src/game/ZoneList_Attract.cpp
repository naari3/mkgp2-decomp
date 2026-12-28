/* clAttract tail of clAreaData.cpp; kept as a separate nondeferred unit so its
 * class action follows the area-family tables without changing text order. */
#include "game/types/size_t.h"
struct clSceneInterface;
extern "C" struct clSceneInterface *clCSSceneAttract_Create(void);
#include "game/types/operator_new.h"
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

extern "C" struct clJobRunner *clAttract_Create(void) {
    return new clAttract;
}

