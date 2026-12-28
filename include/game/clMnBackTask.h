#ifndef GAME_CLMNBACKTASK_H
#define GAME_CLMNBACKTASK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clMnHandleTask;
struct clMnPedalSprTask;
struct clMnTimeSprTask;

extern "C" {

struct clMnPedalSprTask *clMnPedalSprTask_Create(int type, int layer, int id);
struct clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id);

}

#endif /* GAME_CLMNBACKTASK_H */
