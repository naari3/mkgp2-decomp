#ifndef GAME_LAKITUSTART_H
#define GAME_LAKITUSTART_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct LakituStart;

#ifdef __cplusplus
extern "C" {
#endif

void LakituStart_SetCountdownHoldFrames(struct LakituStart *lakitu, int frames);
int Object_RenderJObjIfWithinRange(struct LakituStart *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LAKITUSTART_H */
