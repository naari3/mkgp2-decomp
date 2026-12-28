#ifndef GAME_CLCSPARTSPLAYDEMO_H
#define GAME_CLCSPARTSPLAYDEMO_H

/* Functions of clCSScenePlayDemo.cpp that other units call. */

struct clCSPartsPlayDemo;

extern "C" {

/* demo: index into demoEntries (clCSScenePlayDemo.cpp) */
struct clCSPartsPlayDemo *clCSPartsPlayDemo_Create(int demo);

}

#endif /* GAME_CLCSPARTSPLAYDEMO_H */
