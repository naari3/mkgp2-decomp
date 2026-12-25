#ifndef GAME_CLMNBACKTASK_H
#define GAME_CLMNBACKTASK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HandleF.h"
#include "game/types/clMnTimeSprTask.h"

#ifdef __cplusplus
extern "C" {
#endif

void clMnHandleTask_Close(void *);
void clMnPedalSprTask_Close(void *);
HandleF *clMnPedalSprTask_Create(int type, int obj, int id);
clMnTimeSprTask *clMnTimeSprTask_Create(int layer, int id);
void clMnTimeSprTask_SetPos(clMnTimeSprTask *self, float x, float y);
void clMnTimeSprTask_SetTimer(clMnTimeSprTask *self, int timer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNBACKTASK_H */
