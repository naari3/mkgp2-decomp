#ifndef GAME_TYPES_PLAYCAMMTXBUF_H
#define GAME_TYPES_PLAYCAMMTXBUF_H

/* The play camera's heap-owned 4x4 view matrix. Defined in a header in the
 * original: with -sym on the destructor (~PlayCamMtxBuf, 0x80064CD4) goes to
 * this header's .text, after playcamera.cpp's own functions and after
 * Mtx34Orthonormalize.h's. */
#include "game/types/Matrix44.h"
#include "game/types/operator_new.h"

struct PlayCamMtxBuf {
    Matrix44 *m;
    PlayCamMtxBuf(Matrix44 *p) : m(p) {}
    ~PlayCamMtxBuf() { delete m; }
};

#endif /* GAME_TYPES_PLAYCAMMTXBUF_H */
