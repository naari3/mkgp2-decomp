#ifndef GAME_DRAWMANAGERFRAME_H
#define GAME_DRAWMANAGERFRAME_H

/* The end of a scene's draw pass through the draw manager. In its own
 * header so that only its users carry the inline. */

#include "game/singleton/DrawManager.h"

struct clDrawManager;
#ifdef __cplusplus
extern "C" {
#endif
void clDrawMan_EndFrame_NoOp(struct clDrawManager *self);
void clDrawMan_Buckets_Dispatch(struct clDrawManager *self);
void ItemObjectManager_Render(void);
void DrawEffect_TickAndCull(void);
#ifdef __cplusplus
}
#endif

/* Close the frame and draw what the buckets collected. */
static inline void DrawManager_FlushFrame(void)
{
    clDrawMan_EndFrame_NoOp(DrawManager_Get());
    clDrawMan_Buckets_Dispatch(DrawManager_Get());
}

/* The end of a race or demo frame: the item objects drawn, the effects
 * ticked and culled, then the frame flushed. */
static inline void Scene_DrawItemsAndFlush(void)
{
    ItemObjectManager_Render();
    DrawEffect_TickAndCull();
    DrawManager_FlushFrame();
}

#endif /* GAME_DRAWMANAGERFRAME_H */
