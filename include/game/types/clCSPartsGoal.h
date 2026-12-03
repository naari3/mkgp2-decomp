#ifndef GAME_TYPES_CLCSPARTSGOAL_H
#define GAME_TYPES_CLCSPARTSGOAL_H

#include "game/types/size_t.h"
void operator delete(void *);
extern "C" void MemoryManager_TimedFree(void *p);

/* clCSPartsGoal (LogoAnim.c). The unit is the first user of the task
 * interfaces in link order and emits their weak tables and destructors. */
#define CLYTASK_EMIT_VTABLES
#define CLYTASK_CLASS_DELETE
#include "game/types/clYTaskInterface.h"

struct clCSPartsGoal : clCTaskInterface {
    void *obj;
    int done;
    float t;
    virtual void Finish() { delete this; }
    virtual ~clCSPartsGoal();
    virtual void Update();
    virtual void Draw();
    clCSPartsGoal(void *o, int a);
};

#endif /* GAME_TYPES_CLCSPARTSGOAL_H */
