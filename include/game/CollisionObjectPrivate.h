#include "game/Collision.h"

/*
 * Collision manager (0x80208E30..0x80209330): two lists of object chains,
 * tested pairwise once per frame, plus the object setup helpers.
 */

extern "C" {
void CollisionTest_TestPair(void *self, CollisionObject *a, CollisionObject *b);
}

#include "game/types/clObjCollChecker.h"

extern "C" void PtrVec_InsertFill(PtrVec *v, CollisionObject **pos, int n, CollisionObject **val);


