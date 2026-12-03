#ifndef GAME_TYPES_CLINTCOUNTER801F_H
#define GAME_TYPES_CLINTCOUNTER801F_H

extern "C" void MemoryManager_TimedFree(void *p);

/* The counter base (inline destructor): this unit makes a weak copy of its
 * table, which mwld drops (zeros at 0x804E5290). */
#include "game/types/clCounterInterface.h"

/* Integer counter (clIntCounter of game/FlowScene.h); its destructor is the
 * key function, so this unit emits its table. FAKEMATCH: the base list,
 * table, record and name come out before clEzMenu's (class actions are a
 * stack); tools/data_order.json puts them after, as in the target. */
class clIntCounter : public clCounterInterface {
public:
    virtual ~clIntCounter();
    static void operator delete(void *p) { MemoryManager_TimedFree(p); }
};

clIntCounter::~clIntCounter() {}

/* Owning holder whose throw() destructor deletes the held object. */
class Owned801F2724 {
public:
    virtual ~Owned801F2724();
};

struct Holder801F2724 {
    Owned801F2724 *p;
    ~Holder801F2724() throw();
};

Holder801F2724::~Holder801F2724() throw() { delete p; }

#endif
