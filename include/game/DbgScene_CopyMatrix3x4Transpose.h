#ifndef GAME_DBGSCENE_COPYMATRIX3X4TRANSPOSE_H
#define GAME_DBGSCENE_COPYMATRIX3X4TRANSPOSE_H

/* DbgScene_CopyMatrix3x4Transpose is defined in src/game/MathLib.c (one of its two transposes);
 * the callers' declaration, kept here so that they need not change. */


#ifdef __cplusplus
extern "C" {
#endif

void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DBGSCENE_COPYMATRIX3X4TRANSPOSE_H */
