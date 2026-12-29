#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_TOBJ_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_TOBJ_H

#ifdef __cplusplus
extern "C" {
#endif

void HSD_TObjClearReflectionOffset(void);
void HSD_TObjSetReflectionOffset(float x, float y);
struct HSD_TObj *HSD_TObjGetNext(struct HSD_TObj *tobj);


void HSD_TObjSetUVMtx(void* p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_TOBJ_H */
