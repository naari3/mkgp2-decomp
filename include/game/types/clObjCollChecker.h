#ifndef GAME_TYPES_CLOBJCOLLCHECKER_H
#define GAME_TYPES_CLOBJCOLLCHECKER_H

#include "game/types/size_t.h"

struct CollisionObject;
extern "C++" {
void operator delete(void *);
}

/* clObjCollChecker (the name the race scenes log its heap use under): the
 * object collision manager of src/game/CollisionMgr.cpp, 0x18 bytes. Two
 * lists of collision objects, tested pairwise once per frame. Its functions
 * keep their CollisionMgr_* symbol names. */
struct PtrVecData {
    int cap;
    int count;
    CollisionObject **data;
    ~PtrVecData() {
        if (data) {
            operator delete(data);
        }
    }
};

struct PtrVecBase : PtrVecData {
    ~PtrVecBase() {}
};

struct PtrVec : PtrVecBase {
    PtrVec();
    ~PtrVec() {}
    CollisionObject **begin() { return data; }
    CollisionObject **end() { return data + count; }
    CollisionObject **erase(CollisionObject **pos);
};

struct clObjCollChecker {
    PtrVec lists[2];
    clObjCollChecker();
    ~clObjCollChecker();
    void Update();
    void Add(CollisionObject *obj, int list);
};

#endif /* GAME_TYPES_CLOBJCOLLCHECKER_H */
