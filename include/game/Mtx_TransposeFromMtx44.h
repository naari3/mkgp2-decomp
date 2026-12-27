#ifndef GAME_MTX_TRANSPOSEFROMMTX44_H
#define GAME_MTX_TRANSPOSEFROMMTX44_H

/* Mtx_TransposeFromMtx44 is defined in src/game/MathLib.c (one of its two transposes);
 * the callers' declaration, kept here so that they need not change. */


#ifdef __cplusplus
extern "C" {
#endif

void Mtx_TransposeFromMtx44(void *dst, float src[4][4]);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MTX_TRANSPOSEFROMMTX44_H */
