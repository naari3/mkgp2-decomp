#ifndef GAME_TYPES_CLCSPARTSGOAL_H
#define GAME_TYPES_CLCSPARTSGOAL_H

#include "game/types/size_t.h"
void operator delete(void *);
extern "C" void MemoryManager_TimedFree(void *p);

/* clCSPartsGoal (LogoAnim.c). The task interfaces are keyless here: inline
 * destructor, pure task slots, so their vtables and destructors are emitted
 * (weak) by the unit, the first user in link order. */
class clYTaskInterface {
public:
    virtual ~clYTaskInterface() {}
    virtual void Delete() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    int id;
    int f8;
    int fC;
    clYTaskInterface(int i) : id(i), f8(0), fC(0) {}
};

class clCTaskInterface : public clYTaskInterface {
public:
    clCTaskInterface(int i) : clYTaskInterface(i) {}
    virtual ~clCTaskInterface() {}
    virtual void Delete() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    static void operator delete(void *p) { MemoryManager_TimedFree(p); }
};
struct clCSPartsGoal : clCTaskInterface {
    void *obj;
    int done;
    float t;
    virtual void Delete() { delete this; }
    virtual ~clCSPartsGoal();
    virtual void Update();
    virtual void Draw();
    clCSPartsGoal(void *o, int a);
};

#endif /* GAME_TYPES_CLCSPARTSGOAL_H */
