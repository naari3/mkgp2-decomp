/* clAttract: the attract mode job, which runs the attract scene
 * (clCSSceneAttract). A file of its own after clAreaData.cpp, built without
 * -inline deferred, so its functions follow that file's tables in address
 * order. */
#include "game/types/size_t.h"
#include "game/clCSSceneCreators.h"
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

extern "C" clJobRunner *clAttract_Create() {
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
    return FLOWJUMP_STAY;
}

void clAttract::Draw() {
    if (task) {
        task->Draw();
    }
}
