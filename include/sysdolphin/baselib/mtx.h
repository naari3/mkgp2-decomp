#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_MTX_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_MTX_H

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */

#ifdef __cplusplus
extern "C" {
#endif
/* the definitions' vec is a Vec3 * */
void HSD_MtxGetTranslate(float (*mat)[4], float *vec);
void HSD_MtxGetRotation(float (*mat)[4], float *vec);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_MTX_H */
