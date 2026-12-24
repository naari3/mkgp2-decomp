#ifndef GAME_TYPES_CLINTCOUNTER801F_H
#define GAME_TYPES_CLINTCOUNTER801F_H

/* clIntCounter's key function: clEzMenu.cpp, which includes this last,
 * emits its table (the base's weak copy is dropped: zeros at 0x804E5290).
 * FAKEMATCH: the base list, table, record and name come out before
 * clEzMenu's (class actions are a stack); tools/data_order.json puts them
 * after, as in the target. */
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
