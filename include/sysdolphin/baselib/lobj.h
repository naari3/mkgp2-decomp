#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_LOBJ_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_LOBJ_H

struct HSD_LObj;

#ifdef __cplusplus
extern "C" {
#endif

void HSD_LObjAddCurrent(void *rt);
void HSD_LObjDeleteCurrentAll(int);
struct HSD_LObj *HSD_LObjLoadDesc(void *desc);
void HSD_LObjRemoveAll(void *rt);
void HSD_LObjSetupInit(void *cobj);
void HSD_LObjSetupSpecularInit(float (*pmtx)[4]);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_LOBJ_H */
