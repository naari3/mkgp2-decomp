#ifndef GAME_LOBJLIST_H
#define GAME_LOBJLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SceneModel;

struct LObjList;

#ifdef __cplusplus
extern "C" {
#endif

/* LObjList::ApplyForCObj under its symbol name, for the callers that keep
 * it (clCSSceneAttract, clFlowKart_Init.c). */
int LObjList_ApplyForCObj(struct LObjList *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LOBJLIST_H */
