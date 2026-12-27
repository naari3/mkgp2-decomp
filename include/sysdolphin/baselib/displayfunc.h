#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_DISPLAYFUNC_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_DISPLAYFUNC_H

struct HSD_JObj;

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */

#ifdef __cplusplus
extern "C" {
#endif
void HSD_StateInitDirect(int vtxfmt, unsigned long rendermode);
void HSD_JObjMakePositionMtx(struct HSD_JObj *jobj, float (*vmtx)[4], float (*pmtx)[4]);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_DISPLAYFUNC_H */
