#ifndef GAME_LOBJLIST_H
#define GAME_LOBJLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SceneModel;

struct LObjList;

#ifdef __cplusplus
extern "C" {
#endif

int LObjList_ApplyForCObj(struct LObjList *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LOBJLIST_H */
