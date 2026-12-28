#ifndef GAME_ITEMEFFECTSTATE_H
#define GAME_ITEMEFFECTSTATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/RearTarget.h"
#include "game/types/RearTargetPicker.h"

extern "C" {

struct RearTarget *RearTargetPicker_GetTarget(struct RearTargetPicker *self);
int RearTargetPicker_PickNearest(struct RearTargetPicker *self);
void RearTargetPicker_Init(struct RearTargetPicker *self, int type);

}

#endif /* GAME_ITEMEFFECTSTATE_H */
