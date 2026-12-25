#include "game/types/reg_args.h"
#include "game/BootDispatcher.h"
/* main @ 0x800AC894 (size 0x68)
 *
 * Top-level game lifecycle wrapper (a.k.a. RunGameMain). Called from
 * FUN_80003154 (program init).
 *
 * Flow:
 *   1. BootDispatcher(bootScratch)          -- boot 4 段階; bootScratch[0] = test_mode flag
 *   2. DeadCounters_PostBootReset()                        -- post-boot 中間処理
 *   3. FlowDispatcher_Create(&g_sceneDefs, mode)     -- main scene allocation
 *                                              mode default 3; if test mode -> 12
 *   4. MainGameLoop()                       -- per-frame game loop
 *   5. FlowDispatcher_Dtor(scene, 1)                -- scene shutdown
 *   6. Game_Shutdown()                        -- 後始末
 *
 * extab/extabindex (auto-emitted by CW with #pragma exceptions on):
 *   extab      @ 0x8000A150 size 0x8
 *   extabindex @ 0x800227E4 size 0xC  -> { main, 0x68, @etb_8000A150 }
 *
 * Match notes:
 *   - bootScratch is 16 bytes, NOT 20. Ghidra plate "local_18[20]" includes the
 *     r31 spill slot at +0x1C. Real layout: r1+0x8..0x17 = 16-byte buf,
 *     r1+0x1C = r31 spill. Picking [20] forces CW 1.3.2 to round up to 32
 *     (16-byte multiple) and yields frame -0x30 instead of target's -0x20.
 *   - mode must be written with default-then-override (mode=3; if (...) mode=12;)
 *     rather than ternary, so CW emits r3 (lbl) load AFTER the cmp/branch.
 */

extern void BootDispatcher(void *scratch);
#include "game/Profiler.h"
#include "game/types/FlowEntry.h"
extern struct FlowDispatcher *FlowDispatcher_Create(const FlowEntry *table, int mode); /* game/FlowDispatcher.h with the definition's declaration did not replace this here (tried 12-25) */
extern void MainGameLoop(REG_ARGS1(void *scene)); /* game/FlowDispatcher.h with the definition's declaration did not replace this here (tried 12-25) */
extern void FlowDispatcher_Dtor(void *scene, int flag); /* game/FlowDispatcher.h with the definition's declaration did not replace this here (tried 12-25) */

extern const FlowEntry g_sceneDefs[];

#pragma exceptions on
void main(void) {
    unsigned char bootScratch[16];
    struct FlowDispatcher *scene;
    int mode;

    BootDispatcher(bootScratch);
    DeadCounters_PostBootReset();
    mode = 3;
    if (bootScratch[0] == 1) {
        mode = 12;
    }
    scene = FlowDispatcher_Create(g_sceneDefs, mode);
    MainGameLoop(REG_ARGS1(scene)); /* r3 still holds scene */
    FlowDispatcher_Dtor(scene, 1);
    Game_Shutdown();
}
