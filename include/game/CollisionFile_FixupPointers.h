#ifndef GAME_COLLISIONFILE_FIXUPPOINTERS_H
#define GAME_COLLISIONFILE_FIXUPPOINTERS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Turns the file offsets of a loaded collision file into addresses in place;
 * returns the file. */
void *CollisionFile_FixupPointers(void *data);

#ifdef __cplusplus
}
#endif

#endif
