#ifndef GAME_ITEMEFFECTSTATE_H
#define GAME_ITEMEFFECTSTATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/RearTarget.h"
#include "game/types/RearTargetPicker.h"

#ifdef __cplusplus
extern "C" {
#endif

struct RearTarget *ItemEffectMgr_GetPickedSlot(struct RearTargetPicker *self);
int ItemEffectMgr_TickPickLowestTimer(struct RearTargetPicker *self);
void ItemEffectState_Init(struct RearTargetPicker *self, int type);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMEFFECTSTATE_H */
