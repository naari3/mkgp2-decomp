#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_COBJ_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_COBJ_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void HSD_CObjEndCurrent(void);
void *HSD_CObjGetCurrent(void);
void HSD_CObjGetEyePosition(void *, void *output);
float HSD_CObjGetFov(void *);
float HSD_CObjGetNear(void *cobj);
void HSD_CObjGetPerspective(void *cobj, float *a, float *b);
void *HSD_CObjGetViewingMtxPtr(void *cobj);
void *HSD_CObjLoadDesc(void *desc);
void HSD_CObjSetCurrent(void *cobj);
void HSD_CObjSetEyePosition(void *, const void *);
void HSD_CObjSetFrustum(void *cobj, float top, float bottom, float left, float right);
void HSD_CObjSetRoll(void *cobj, float roll);
void HSD_CObjSetInterest(void *, const void *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_COBJ_H */
