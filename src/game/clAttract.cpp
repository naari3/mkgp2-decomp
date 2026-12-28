/* clAttract tail of clAreaData.cpp; kept as a separate nondeferred unit so its
 * class action follows the area-family tables without changing text order. */
#include "game/types/size_t.h"
#include "game/clCSSceneCreators.h"
#include "game/types/operator_new.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clJobRunner.h"
struct clSceneInterface;

struct clAttract : clJobRunner {
    clSceneInterface *task;
    clAttract() { task = clCSSceneAttract_Create(); }
    virtual int Update();
    virtual void Draw();
    virtual ~clAttract();
};

extern "C" struct clJobRunner *clAttract_Create() {
    return new clAttract;
}

clAttract::~clAttract() {
    if (task) {
        task->Destroy();
        task = 0;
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

void clAttract::Draw() {
    if (task) {
        task->Draw();
    }
}
