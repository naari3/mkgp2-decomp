#ifndef GAME_ISESLOT_H
#define GAME_ISESLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CoinJumpFlasher_SetArmed(struct clCarObject *self, unsigned char armed);
void CoinJumpFlasher_Toggle(struct clCarObject *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ISESLOT_H */
