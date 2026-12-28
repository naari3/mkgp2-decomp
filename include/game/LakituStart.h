#ifndef GAME_LAKITUSTART_H
#define GAME_LAKITUSTART_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct LakituStart;

extern "C" {

void LakituStart_SetCountdownHoldFrames(struct LakituStart *lakitu, int frames);
int Object_RenderJObjIfWithinRange(struct LakituStart *self);

}

#endif /* GAME_LAKITUSTART_H */
