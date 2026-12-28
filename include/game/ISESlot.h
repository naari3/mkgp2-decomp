#ifndef GAME_ISESLOT_H
#define GAME_ISESLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

void CarObject_SetIsPlayer(struct clCarObject *self, unsigned char on);
void CarObject_ToggleCoinJump(struct clCarObject *self);

}

#endif /* GAME_ISESLOT_H */
