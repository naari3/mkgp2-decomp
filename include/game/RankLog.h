#ifndef GAME_RANKLOG_H
#define GAME_RANKLOG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clRankLog;

struct clRankLog;
extern "C" {


void Empty_NokoNokoHook(int hook, int value, int text);
void TitleTracker_Empty_PreFinalizeHook(unsigned int tracker, int kartSlot);
struct clRankLog *TitleTracker_GetOrCreateSingleton(void);

}

#include "game/types/clRankLog.h"

#endif /* GAME_RANKLOG_H */
