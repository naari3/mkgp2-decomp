#ifndef GAME_PATHFOLLOWERAUX_H
#define GAME_PATHFOLLOWERAUX_H

/* Functions of PathFollowerAux.c that other units call. */

#ifdef __cplusplus
extern "C" {
#endif

void *PathFollower_EnsureAuxAlloc(void);
void PathFollower_ReleaseAuxAlloc(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PATHFOLLOWERAUX_H */
