#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_TOBJ_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_TOBJ_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void HSD_TObjClearReflectionOffset(void);
void HSD_TObjSetReflectionOffset(float x, float y);
struct HSD_TObj *HSD_TObjGetNext(struct HSD_TObj *tobj);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TObjView.h"

#ifdef __cplusplus
extern "C" {
#endif

void HSD_TObjSetUVMtx(void* p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_TOBJ_H */
