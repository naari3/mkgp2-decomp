#ifndef GAME_CLMNBACKTASK_H
#define GAME_CLMNBACKTASK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HandleF;
struct clMnHandleTask;
struct clMnPedalSprTask;
struct clMnTimeSprTask;

#ifdef __cplusplus
extern "C" {
#endif

void clMnHandleTask_Close(struct clMnHandleTask *self);
void clMnPedalSprTask_Close(struct clMnPedalSprTask *self);
struct HandleF *clMnPedalSprTask_Create(int type, int obj, int id);
struct clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id);
void clMnTimeSprTask_SetPos(struct clMnTimeSprTask *self, float x, float y);
void clMnTimeSprTask_SetTimer(struct clMnTimeSprTask *self, int timer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNBACKTASK_H */
