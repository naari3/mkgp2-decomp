#ifndef GAME_CLITEMBOXMANAGER_H
#define GAME_CLITEMBOXMANAGER_H

/* clItemBoxManager.cpp's C-linkage functions, as defined there; the class is
 * in game/types/clItemBoxManager.h. */


struct clItemBoxManager;

#ifdef __cplusplus
extern "C" {
#endif

struct clItemBoxManager *clItemBoxManager_GetOrCreate(void *table);
void clItemBoxManager_Draw(struct clItemBoxManager *self);
void clItemBoxManager_Update(struct clItemBoxManager *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLITEMBOXMANAGER_H */
