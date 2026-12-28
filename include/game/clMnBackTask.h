#ifndef GAME_CLMNBACKTASK_H
#define GAME_CLMNBACKTASK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clMnHandleTask;
struct clMnPedalSprTask;
struct clMnTimeSprTask;

extern "C" {

void clMnHandleTask_Close(struct clMnHandleTask *self);
void clMnPedalSprTask_Close(struct clMnPedalSprTask *self);
struct clMnPedalSprTask *clMnPedalSprTask_Create(int type, int layer, int id);
struct clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id);
void clMnTimeSprTask_SetPos(struct clMnTimeSprTask *self, float x, float y);
void clMnTimeSprTask_SetTimer(struct clMnTimeSprTask *self, int timer);

}

#endif /* GAME_CLMNBACKTASK_H */
