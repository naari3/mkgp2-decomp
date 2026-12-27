#ifndef GAME_PATHDATA_H
#define GAME_PATHDATA_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *PathFollower_EnsureGlobalAlloc(void);
void PathFollower_ReleaseGlobalAlloc(void);
void PathFollower_Render(void *pf, int arg);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PATHDATA_H */
