#ifndef GAME_TYPES_CLCSPARTSGOAL_H
#define GAME_TYPES_CLCSPARTSGOAL_H

#include "game/types/size_t.h"
extern "C++" {
void operator delete(void *);
}
extern "C" void MemoryManager_TimedFree(void *p);

/* clCSPartsGoal (game/LogoAnim.cpp): the "goal" logo (resource 0x139F) the
 * result screens show. */
#include "game/types/clYTaskInterface.h"

struct clCSPartsGoal : clCTaskInterface {
    int layer;
    int done;
    float t;
    virtual void Finish() { delete this; }
    virtual ~clCSPartsGoal();
    virtual void Update();
    virtual void Draw();
    clCSPartsGoal(int layer, int id);
};

#endif /* GAME_TYPES_CLCSPARTSGOAL_H */
