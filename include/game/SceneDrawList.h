#ifndef GAME_SCENEDRAWLIST_H
#define GAME_SCENEDRAWLIST_H

struct clRom;

void SceneLights_Init();
int SceneLights_RegisterArchive(struct clRom *archive, int mode);
void SceneLights_Reset();
extern "C" {


}

#endif /* GAME_SCENEDRAWLIST_H */
