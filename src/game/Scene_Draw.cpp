/* Draw the current flow object (MainGameLoop, FlowDispatcher). */
#include "game/types/FlowObject.h"

extern "C" void Scene_Draw(FlowObject *scene)
{
    scene->Draw();
}
