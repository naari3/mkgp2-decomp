#ifndef GAME_MTX_TRANSPOSETOMTX44_H
#define GAME_MTX_TRANSPOSETOMTX44_H

/* Mtx_TransposeToMtx44 is defined in src/game/MathLib.c (one of its two transposes);
 * the callers' declaration, kept here so that they need not change. */


#ifdef __cplusplus
extern "C" {
#endif

void Mtx_TransposeToMtx44(float dst[4][4], const void *src);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MTX_TRANSPOSETOMTX44_H */
