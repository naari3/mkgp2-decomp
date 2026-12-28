#ifndef GAME_PATHDATA_H
#define GAME_PATHDATA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void *PathFollower_EnsureGlobalAlloc(void);
void PathFollower_ReleaseGlobalAlloc(void);
void PathFollower_Render(void *pf, int arg);

}

#endif /* GAME_PATHDATA_H */
