#ifndef GAME_CLMNPOPUP_H
#define GAME_CLMNPOPUP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/FlowSceneList.h"

#ifdef __cplusplus
extern "C" {
#endif

int MsgPopup_GetCurrent(void);
void MsgPopup_Open(int id);
void clMnTaskManager_Kill(FlowSceneList *, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNPOPUP_H */
