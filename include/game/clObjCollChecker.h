#ifndef GAME_CLOBJCOLLCHECKER_H
#define GAME_CLOBJCOLLCHECKER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct clObjCollChecker;
struct CollisionObject;
float CollisionTest_CalcPenetration(struct clObjCollChecker *self, struct CollisionObject *a, struct CollisionObject *b);
#ifndef CLOBJCOLLCHECKER_OWNER /* the callers' view; clObjCollChecker.cpp defines it as `void CollisionMgr_Render(void)` */
void CollisionMgr_Render(void *p);
#endif
void CollisionMgr_Update(void *coll);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLOBJCOLLCHECKER_H */
