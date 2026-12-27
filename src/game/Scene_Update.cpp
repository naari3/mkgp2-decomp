/* Run one frame of the current flow object (MainGameLoop, FlowDispatcher):
 * its Update returns the next flow index, or -2 to stay. */
#include "game/types/clJobRunner.h"

extern "C" int Scene_Update(clJobRunner *scene) {
    return scene->Update();
}
