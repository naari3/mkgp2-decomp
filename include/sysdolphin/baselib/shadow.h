#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H

/* Declarations of sysdolphin's shadow.c functions that game units call
 * (the definitions' types; typedefs written as the builtins they name). */

struct HSD_Shadow;

#ifdef __cplusplus
extern "C" {
#endif
struct HSD_Shadow *HSD_ShadowAlloc(void);
void HSD_ShadowRemove(struct HSD_Shadow *shadow);
void HSD_ShadowSetSize(struct HSD_Shadow *shadow, unsigned short width, unsigned short height);
void HSD_ShadowSetActive(struct HSD_Shadow *shadow, int active);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_SHADOW_H */
