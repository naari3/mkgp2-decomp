#ifndef GAME_SCENEDRAWLIST_H
#define GAME_SCENEDRAWLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clRom;

extern "C" {

void SceneDrawList_Init(void);
int SceneDrawList_RegisterArchive(struct clRom *archive, int mode);
void SceneDrawList_Reset(void);

}

#endif /* GAME_SCENEDRAWLIST_H */
