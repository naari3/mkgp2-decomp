#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_MOBJ_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_MOBJ_H

struct HSD_MObj;
struct HSD_TObj;

#ifdef __cplusplus
extern "C" {
#endif

void *HSD_MObjGetDefaultClass(void);
struct HSD_TObj *HSD_MObjGetTObj(struct HSD_MObj *mobj);
void HSD_MObjSetDefaultClass(void *info);
void HSD_MObjSetTevStageCallback(void *cb);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_MOBJ_H */
