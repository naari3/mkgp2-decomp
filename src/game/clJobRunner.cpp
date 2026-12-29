/* clJobRunner (0x8002CD7C..0x8002CE4C): the base class of everything the flow
 * table runs, and the two calls FlowDispatcher::MainLoop makes on the current
 * one. Built with -inline deferred: the functions are generated from the last
 * to the first, so the source runs against the addresses. */
#include "game/clJobRunner.h"
#include "game/WrapInRange.h"

clJobRunner::clJobRunner() {}

clJobRunner::~clJobRunner() {}

/* Run one frame of the current flow object: its Update returns the next flow
 * index, or FLOWJUMP_STAY to stay. */
extern "C" int Scene_Update(clJobRunner *scene)
{
    return scene->Update();
}

/* Draw the current flow object. */
extern "C" void Scene_Draw(clJobRunner *scene)
{
    scene->Draw();
}

/* `value` kept in lo..hi by wrapping: past hi gives lo, below lo gives hi.
 * Not of this class; it stands in front of Scene_Draw in the image and behind
 * FlowDispatcher.cpp's header functions, so it is this file's. */
extern "C" int WrapInRange(int value, int lo, int hi)
{
    if (value > hi) {
        return lo;
    }
    if (value < lo) {
        return hi;
    }
    return value;
}
