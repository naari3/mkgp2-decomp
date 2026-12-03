#ifndef GAME_TYPES_DLISTVEC_H
#define GAME_TYPES_DLISTVEC_H

/* Plain float triple the display-list extractors read positions into
 * (dolphin/mtx.h's Vec pulls in libc headers these units cannot use). */
typedef struct DListVec { float x, y, z; } DListVec;

#endif /* GAME_TYPES_DLISTVEC_H */
