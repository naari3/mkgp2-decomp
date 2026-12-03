/*
 * PathFollower_EnsureGlobalAlloc @ 0x801DC5F8.
 *
 * Lazy-init singleton getter: returns the global singleton pointer at
 * g_pathFollowerGlobalAlloc, allocating it via Alloc(1) on first call.
 *
 * The TU sits in `game` lib (CW 1.3.2). #pragma exceptions on/reset wraps
 * the function so CW auto-emits the extab/extabindex entry (matches the
 * AI_GetYaw / CourseBgm_Free template for singletons in this lib).
 */

extern void *Alloc(int size);
extern void *g_pathFollowerGlobalAlloc;

void *PathFollower_EnsureGlobalAlloc(void) {
    if (g_pathFollowerGlobalAlloc == 0) {
        g_pathFollowerGlobalAlloc = Alloc(1);
    }
    return g_pathFollowerGlobalAlloc;
}
