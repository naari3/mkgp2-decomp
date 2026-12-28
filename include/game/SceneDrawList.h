#ifndef GAME_SCENEDRAWLIST_H
#define GAME_SCENEDRAWLIST_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clRom;

extern "C" {

void SceneLights_Init();
int SceneLights_RegisterArchive(struct clRom *archive, int mode);
void SceneLights_Reset();

}

#endif /* GAME_SCENEDRAWLIST_H */
