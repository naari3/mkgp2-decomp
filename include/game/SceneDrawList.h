#ifndef GAME_SCENEDRAWLIST_H
#define GAME_SCENEDRAWLIST_H

struct clRom;

extern "C" {

void SceneLights_Init();
int SceneLights_RegisterArchive(struct clRom *archive, int mode);
void SceneLights_Reset();

}

#endif /* GAME_SCENEDRAWLIST_H */
