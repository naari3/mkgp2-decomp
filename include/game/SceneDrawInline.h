#ifndef GAME_SCENEDRAWINLINE_H
#define GAME_SCENEDRAWINLINE_H

/* A step of the frame the race, challenge and demo scenes draw. In its own
 * header so that only its users carry it. */

#include "game/SceneFog.h"
#include "game/TransparentDraw.h"
#include "game/types/clCamera.h"
#include "game/types/clDrawManager.h"
#include "game/types/teSingleton.h"

/* Draw the sorted transparent list, flush the camera's debug lines and set
 * the course fog. The camera member goes by address (the scenes read it
 * after the first call); its type differs between scenes. */
template <class Camera>
inline void Scene_DrawTransparentAndFog(Camera **scene)
{
    SceneLights_SelectNearest();
    (*scene)->DebugFlush();
    SceneFog_Apply();
}

/* The start of a scene's drawing: the draw buckets cleared, then the
 * transparent list and the fog. */
static inline void Scene_BeginDraw(clCamera *&scene)
{
    teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
    Scene_DrawTransparentAndFog(&scene);
}

#endif /* GAME_SCENEDRAWINLINE_H */
