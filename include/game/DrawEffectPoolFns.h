#ifndef GAME_DRAWEFFECTPOOLFNS_H
#define GAME_DRAWEFFECTPOOLFNS_H

/* The functions of DrawEffectPool.cpp that the scenes call, as that unit
 * defines them (game/DrawEffectPool.h holds the pool and its inline
 * allocator). */

struct DrawEffect;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

void CourseObjectManager_Init(void);
void DrawEffect_TickAndCull(void);
void VfxSlotMgr_Shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DRAWEFFECTPOOLFNS_H */
