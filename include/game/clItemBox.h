#ifndef GAME_CLITEMBOX_H
#define GAME_CLITEMBOX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DebrisResponder.h"

#ifdef __cplusplus
extern "C" {
#endif

void clItemBoxManager_Bind(int index);
void clItemBoxManager_LoadAssets(void);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_UnbindCurrent(void);
void clItemBoxResponder_DebrisArray_Dtor(DebrisResponder*,int);
void clItemBoxResponder_Rebind(DebrisResponder *self);
unsigned char clItemBoxResponder_TickDebris(DebrisResponder *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLITEMBOX_H */
