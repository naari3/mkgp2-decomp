#ifndef GAME_TYPES_CLOBJCOLLCHECKER_H
#define GAME_TYPES_CLOBJCOLLCHECKER_H

#include "game/types/size_t.h"

struct CollisionObject;
extern "C++" {
#include <vector>
}

/* clObjCollChecker (the name the race scenes log its heap use under): the
 * object collision manager of src/game/clObjCollChecker.cpp, 0x18 bytes. Two
 * lists of collision objects, tested pairwise once per frame. Its functions
 * keep their CollisionMgr_* / CollisionTest_* / Col_* symbol names. */
struct clObjCollChecker {
    std::vector<CollisionObject *> lists[2];
    clObjCollChecker();
    ~clObjCollChecker();
    void Update();
    void Add(CollisionObject *obj, int list);
    float CalcPenetration(CollisionObject *a, CollisionObject *b);
    float SphereBox(CollisionObject *a, CollisionObject *b);
    void TestPair(CollisionObject *a, CollisionObject *b);
    void Render();  /* empty (a debug draw) */
};

#endif /* GAME_TYPES_CLOBJCOLLCHECKER_H */
