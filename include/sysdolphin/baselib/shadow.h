#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H

/* The shadow and sysdolphin's shadow.c functions that game units call
 * (the definitions' types; typedefs written as the builtins they name). */

struct HSD_Shadow;
struct HSD_LObj;
struct HSD_JObj;
struct HSD_ViewingRect;
struct Vec;

#include "sysdolphin/baselib/debug.h"

#ifdef __cplusplus
extern "C" {
#endif
/* The shadow (libs/melee/src/sysdolphin/baselib/shadow.h has the same
 * layout). intensity is the shadow's grey level; the game keeps its light in
 * user_data, here lobj. */
struct SRSList {
    struct SRSList *next;
    struct HSD_JObj *data;
};
struct HSD_CObj;
struct HSD_TObj;
struct HSD_Shadow {
    struct SRSList *objects;
    struct HSD_CObj *camera;   /* 0x04 */
    struct HSD_TObj *texture;  /* 0x08 */
    float scaleS, scaleT;      /* 0x0C */
    float transS, transT;      /* 0x14 */
    int active;                /* 0x1C */
    unsigned char intensity;   /* 0x20 */
    struct HSD_LObj *lobj;     /* 0x24, user_data */
};

/* shadow.h's setters; the assert lines are the original header's. */
static inline void HSD_ShadowSetIntensity(struct HSD_Shadow *shadow, unsigned char intensity)
{
    if (shadow == 0) {
        __assert("shadow.h", 103, "shadow");
    }
    shadow->intensity = intensity;
}

static inline void HSD_ShadowSetLObj(struct HSD_Shadow *shadow, struct HSD_LObj *lobj)
{
    if (shadow == 0) {
        __assert("shadow.h", 118, "shadow");
    }
    shadow->lobj = lobj;
}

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
