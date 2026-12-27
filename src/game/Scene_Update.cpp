/* Run one frame of the current flow object (MainGameLoop, FlowDispatcher):
 * its Update returns the next flow index, or -2 to stay. */
#include "game/types/FlowObject.h"

extern "C" int Scene_Update(FlowObject *scene) {
    return scene->Update();
}
