#ifndef GAME_COLLISIONFILE_FIXUPPOINTERS_H
#define GAME_COLLISIONFILE_FIXUPPOINTERS_H

/* Turns the file offsets of a loaded collision file into addresses in place;
 * returns the file. */
void *CollisionFile_FixupPointers(void *data);

#endif
