#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H

/* Declarations of sysdolphin's shadow.c functions that game units call
 * (the definitions' types; typedefs written as the builtins they name). */

struct HSD_Shadow;
struct HSD_LObj;
struct HSD_JObj;
struct HSD_ViewingRect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif
struct HSD_Shadow *HSD_ShadowAlloc(void);
void HSD_ShadowRemove(struct HSD_Shadow *shadow);
void HSD_ShadowSetSize(struct HSD_Shadow *shadow, unsigned short width, unsigned short height);
void HSD_ShadowSetActive(struct HSD_Shadow *shadow, int active);
void HSD_ShadowInit(struct HSD_Shadow *shadow);
void HSD_ShadowStartRender(struct HSD_Shadow *shadow);
void HSD_ShadowEndRender(struct HSD_Shadow *shadow);
void HSD_ShadowSetEyeFromLight(struct HSD_Shadow *shadow, struct HSD_LObj *lobj, float distance);
void HSD_ShadowAddObject(struct HSD_Shadow *shadow, struct HSD_JObj *jobj);
void HSD_ShadowDeleteObject(struct HSD_Shadow *shadow, struct HSD_JObj *jobj);
void HSD_ShadowSetViewingRect(struct HSD_Shadow *shadow, float top, float bottom, float left, float right);
void HSD_ViewingRectInit(struct HSD_ViewingRect *rect, struct Vec *position, struct Vec *interest, struct Vec *up,
                         int perspective);
int HSD_ViewingRectCheck(struct HSD_ViewingRect *rect);
void HSD_ViewingRectAddSphere(struct HSD_ViewingRect *rect, struct Vec *position, float radius);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H */
