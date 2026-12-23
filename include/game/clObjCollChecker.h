#ifndef GAME_CLOBJCOLLCHECKER_H
#define GAME_CLOBJCOLLCHECKER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CollisionMgr_Render(void *p);
void CollisionMgr_Update(void *coll);
void CollisionMgr_dtor(void *p, int flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLOBJCOLLCHECKER_H */
