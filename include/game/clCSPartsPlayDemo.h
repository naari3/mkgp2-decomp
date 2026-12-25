#ifndef GAME_CLCSPARTSPLAYDEMO_H
#define GAME_CLCSPARTSPLAYDEMO_H

/* Functions of clCSPartsPlayDemo.cpp that other units call. */

struct clCSPartsPlayDemo;

#ifdef __cplusplus
extern "C" {
#endif

/* demo: index into demoEntries (clCSScenePlayDemo.cpp) */
struct clCSPartsPlayDemo *clCSPartsPlayDemo_Create(int demo);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCSPARTSPLAYDEMO_H */
