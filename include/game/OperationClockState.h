#ifndef GAME_OPERATIONCLOCKSTATE_H
#define GAME_OPERATIONCLOCKSTATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/OperationClockState.h"

#ifdef __cplusplus
extern "C" {
#endif

int DailyClock_GetCurrentSeconds(void *clock);
int OperationClockState_CommitDelta(OperationClockState *st);
int OperationClockState_RefreshCurrent(OperationClockState *st);
void OperationClockState_Reset(OperationClockState *st);
int OperationClockState_StartTick(OperationClockState *st);

#ifdef __cplusplus
}
#endif

#endif /* GAME_OPERATIONCLOCKSTATE_H */
