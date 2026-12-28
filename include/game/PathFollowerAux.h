#ifndef GAME_PATHFOLLOWERAUX_H
#define GAME_PATHFOLLOWERAUX_H

/* Functions of PathFollowerAux.cpp that other units call. */

extern "C" {

void *PathFollower_EnsureAuxAlloc(void);
void PathFollower_ReleaseAuxAlloc(void);

}

#endif /* GAME_PATHFOLLOWERAUX_H */
