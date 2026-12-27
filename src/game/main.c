#include "game/types/reg_args.h"
#include "game/BootDispatcher.h"
/* main @ 0x800AC894 (size 0x68): boot, build the scene dispatcher (test
 * mode when the boot asked for it), run the game loop, shut down. Called
 * from __start.
 *
 * Match notes:
 *   - The boot buffer is 16 bytes (r1+0x8..0x17; r31 is saved at +0x1C).
 *     A 20-byte buffer rounds the frame up to 0x30 instead of 0x20.
 *   - mode is set to 3 and then overridden, not chosen with ?:, so the
 *     g_sceneDefs load comes after the compare.
 */

#include "game/Profiler.h"
#include "game/types/FlowEntry.h"
extern struct FlowDispatcher *FlowDispatcher_Create(const FlowEntry *table, int mode); /* FlowDispatcher.cpp's functions have no C header: game/types/FlowDispatcher.h is C++ (a struct with a constructor), and main.c is C */
extern void MainGameLoop(REG_ARGS1(void *scene)); /* see FlowDispatcher_Create */
extern void FlowDispatcher_Dtor(void *scene, int flag); /* FlowDispatcher::~FlowDispatcher by its link name (FlowDispatcher.cpp) */

extern const FlowEntry g_sceneDefs[];

void main(void) {
    unsigned char serviceMode[16]; /* BootDispatcher sets [0] to 1 for test mode */
    struct FlowDispatcher *scene;
    int mode;

    BootDispatcher(serviceMode);
    DeadCounters_PostBootReset();
    mode = 3;
    if (serviceMode[0] == 1) {
        mode = 12;
    }
    scene = FlowDispatcher_Create(g_sceneDefs, mode);
    MainGameLoop(REG_ARGS1(scene)); /* r3 still holds scene */
    FlowDispatcher_Dtor(scene, 1);
    Game_Shutdown();
}
