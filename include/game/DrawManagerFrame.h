#ifndef GAME_DRAWMANAGERFRAME_H
#define GAME_DRAWMANAGERFRAME_H

/* The end of a scene's draw pass through the draw manager. In its own
 * header so that only its users carry the inline. */

#include "game/types/teSingleton.h"
class clDrawManager;
#include "game/clDrawManager.h"

extern "C" {
void ItemObjectManager_Render(void);
void DrawEffect_TickAndCull(void);
}

/* Close the frame and draw what the buckets collected. */
static inline void DrawManager_FlushFrame(void)
{
    clDrawMan_EndFrame_NoOp(teSingleton<clDrawManager>::GetInstance());
    teSingleton<clDrawManager>::GetInstance()->Dispatch();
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
