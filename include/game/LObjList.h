#ifndef GAME_LOBJLIST_H
#define GAME_LOBJLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SceneModel;

#ifdef __cplusplus
extern "C" {
#endif

void LObjList_ApplyForCObj(void *);
void LObjList_Destroy(struct SceneModel *list, int flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LOBJLIST_H */
