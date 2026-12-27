/* Draw the current flow object (MainGameLoop, FlowDispatcher). */
#include "game/types/clJobRunner.h"

extern "C" void Scene_Draw(clJobRunner *scene)
{
    scene->Draw();
}
