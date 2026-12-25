#ifndef GAME_SCENEDRAWLIST_H
#define GAME_SCENEDRAWLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clRom;

#ifdef __cplusplus
extern "C" {
#endif

void DMAChannelManager_Init(void);
int SceneDrawList_RegisterArchive(struct clRom *archive, int mode);
void SceneDrawList_Reset(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENEDRAWLIST_H */
