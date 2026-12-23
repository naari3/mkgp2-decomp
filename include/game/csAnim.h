#ifndef GAME_CSANIM_H
#define GAME_CSANIM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ShowAnim;

#ifdef __cplusplus
extern "C" {
#endif

void CSAnim_PlayTrack(struct ShowAnim *a, int frame);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CSANIM_H */
