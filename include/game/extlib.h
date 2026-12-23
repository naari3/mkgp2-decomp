#ifndef GAME_EXTLIB_H
#define GAME_EXTLIB_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct GXChannel;

#ifdef __cplusplus
extern "C" {
#endif

int GXChannel_PushTransform(struct GXChannel *ch, float (*m)[4]);

#ifdef __cplusplus
}
#endif

#endif /* GAME_EXTLIB_H */
