/* 0x8004893C..0x8004895C: YamanaScene_Create, and the menu input singleton
 * that shares this unit's .sbss. */
#include "game/clFlow.h"
#include "game/SceneCreators.h"
#include "game/types/teSingleton.h"

/* The menu input singleton (teSingleton<clMenuInput>::ms_instance). Nothing
 * here reads it: its .sbss slot and
 * teSingleton<clShadowManager>::ms_instance's lie between PathCursor's and
 * NamCam's, each in an 8-byte section of its own, and the two units linked
 * there are CourseEnvironment.cpp and this one. The linker keeps the first
 * copy of a template's static member, so the unit that shows it need not be
 * the class's. */
class clMenuInput;
template <> clMenuInput *teSingleton<clMenuInput>::ms_instance;

/* Debug scene list entry "Yamana" (main.cpp): starts the flow scene. There
 * is no return statement; the target returns what clFlow_Create left in
 * r3, the clFlow job. */
extern "C" clJobRunner *YamanaScene_Create() {
    clFlow_Create();
}
