#ifndef GAME_CLMNBACKTASK_H
#define GAME_CLMNBACKTASK_H

struct clMnPedalSprTask;
struct clMnTimeSprTask;

extern "C" {

struct clMnPedalSprTask *clMnPedalSprTask_Create(int type, int layer, int id);
struct clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id);

}

#endif /* GAME_CLMNBACKTASK_H */
