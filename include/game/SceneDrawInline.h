#ifndef GAME_SCENEDRAWINLINE_H
#define GAME_SCENEDRAWINLINE_H

/* A step of the frame the race, challenge and demo scenes draw. In its own
 * header so that only its users carry it. */

#include "game/SceneFog.h"
#include "game/TransparentDraw.h"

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

#endif /* GAME_SCENEDRAWINLINE_H */
