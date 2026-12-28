/*
 * Warp/dash manager (0x800A8D34..0x800AA888): the per-course zone tables and
 * the manager constructor, the zone queries, the auto-run after a warp, and
 * the zone constructor. The two zone lists are std::vector<WarpZone>; the
 * vector functions the constructor needs (insert, reserve, ...) are
 * instantiated here and follow the file's own functions (-sym on gives each
 * header its own .text, in the order of the first function it emits), and
 * their strings and the RTTI names of the std exceptions follow the unit's
 * own strings in .rodata.
 *
 * Order of the four zone functions: each of them is the first to use some
 * std::vector member, so the compiler holds all four back until the members
 * are instantiated and then generates them last-in first-out. They are
 * written warp first, dash second, and come out dash first.
 */

#include "game/Debug.h"
#include "game/types/Vec3c.h"
#include "game/types/operator_new.h"
#include "game/types/math_fns.h"
#include "game/types/Vec.h"
#include "game/MathInline.h"
#include "game/types/WarpAutoRun.h"
#include "game/types/WarpZone.h"
#include "game/WarpDashMgr.h"
#include "game/WarpZoneQuery.h"
extern "C" {

/* Course-side warp node: four ground corners plus entry/exit points. */
struct WarpNode {
    Vec corner[4]; /* 0x00 */
    Vec exitPos;   /* 0x30 */
    Vec exitAim;   /* 0x3C */
    float exitYaw;   /* 0x48: the heading out of the zone, degrees */
};

} /* extern "C" */

/* The two dash managers; an explicit zero initialiser keeps it in .sdata. */
#pragma explicit_zero_data on
extern "C" WarpDashMgr *g_warpDashMgrs[2] = { 0, 0 };
#pragma explicit_zero_data reset

/* .rodata 0x80326CB0..0x803284C0: per-course warp/dash zone tables. The
 * constructor addresses them from the section anchor, so they live here. */
extern "C" const WarpNode g_warpZones_c6_0[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-6970.0f, 0.0f, -1851.5f}, {-6970.0f, 0.0f, -2148.0f}, 90.0f},
    {{{-5556.0f, -200.0f, 5186.5f}, {-5556.0f, -200.0f, 5483.5f}, {-5666.0f, -200.0f, 5493.5f}, {-5666.0f, -200.0f, 5176.5f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 90.0f},
};
extern "C" const WarpNode g_warpZones_c6_1[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-5606.0f, -200.0f, 5483.5f}, {-5606.0f, -200.0f, 5186.0f}, -90.0f},
    {{{-6920.0f, 0.0f, -2148.5f}, {-6920.0f, 0.0f, -1851.5f}, {-7030.0f, 0.0f, -1841.5f}, {-7030.0f, 0.0f, -2158.5f}}, {3418.5f, -150.0f, 2074.0f}, {3121.5f, -150.0f, 2074.0f}, -90.0f},
};
extern "C" const WarpNode g_warpZones_c6_2[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-3288.5f, 205.0f, -3450.5f}, {-2991.5f, 205.0f, -3450.0f}, 0.0f},
    {{{-6254.6f, -2741.0f, 4791.9f}, {-6106.1f, -2741.0f, 5049.1f}, {-6196.3f, -2741.0f, 5112.7f}, {-6354.9f, -2741.0f, 4838.2f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 60.0f},
};
extern "C" const WarpNode g_warpZones_c6_3[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-6106.1f, -498.0f, 5049.1f}, {-6254.6f, -498.0f, 4791.9f}, -60.0f},
    {{{-2991.5f, -3142.0f, -3240.0f}, {-3288.5f, -3142.0f, -3240.0f}, {-3298.5f, -3142.0f, -3350.0f}, {-2981.5f, -3142.0f, -3350.0f}}, {3418.5f, -150.0f, 2074.5f}, {3121.5f, -150.0f, 2074.5f}, 0.0f},
};
extern "C" const WarpZoneSource g_warpSets_c6[4] = {{g_warpZones_c6_0, 2}, {g_warpZones_c6_1, 2}, {g_warpZones_c6_2, 2}, {g_warpZones_c6_3, 2}};
extern "C" const WarpNode g_dashZones_c6_0[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode g_dashZones_c6_1[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpNode g_dashZones_c6_2[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5818.0f, -2741.0f, 4525.0f}, {-5661.0f, -2741.0f, 4790.0f}, {-6179.0f, -2741.0f, 5097.0f}, {-6338.0f, -2741.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -60.0f},
    {{{-3299.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -2740.0f}, {-3299.0f, 205.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode g_dashZones_c6_3[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-3299.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -2740.0f}, {-3299.0f, -3142.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-5815.0f, -498.0f, 4525.0f}, {-5660.0f, -498.0f, 4787.0f}, {-6179.0f, -498.0f, 5097.0f}, {-6338.0f, -498.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 120.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpZoneSource g_dashSets_c6[4] = {{g_dashZones_c6_0, 4}, {g_dashZones_c6_1, 4}, {g_dashZones_c6_2, 4}, {g_dashZones_c6_3, 4}};
extern "C" const WarpNode g_warpZones_c6_alt_0[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-6970.0f, 0.0f, -1851.5f}, {-6970.0f, 0.0f, -2148.0f}, 90.0f},
    {{{-5556.0f, -200.0f, 5186.5f}, {-5556.0f, -200.0f, 5483.5f}, {-5666.0f, -200.0f, 5493.5f}, {-5666.0f, -200.0f, 5176.5f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 90.0f},
};
extern "C" const WarpNode g_warpZones_c6_alt_1[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-5606.0f, -200.0f, 5483.5f}, {-5606.0f, -200.0f, 5186.0f}, -90.0f},
    {{{-6920.0f, 0.0f, -2148.5f}, {-6920.0f, 0.0f, -1851.5f}, {-7030.0f, 0.0f, -1841.5f}, {-7030.0f, 0.0f, -2158.5f}}, {3418.5f, -150.0f, 2074.0f}, {3121.5f, -150.0f, 2074.0f}, -90.0f},
};
extern "C" const WarpNode g_warpZones_c6_alt_2[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-3288.5f, 205.0f, -3450.5f}, {-2991.5f, 205.0f, -3450.0f}, 0.0f},
    {{{-6254.6f, -2741.0f, 4791.9f}, {-6106.1f, -2741.0f, 5049.1f}, {-6196.3f, -2741.0f, 5112.7f}, {-6354.9f, -2741.0f, 4838.2f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 60.0f},
};
extern "C" const WarpNode g_warpZones_c6_alt_3[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-6106.1f, -498.0f, 5049.1f}, {-6254.6f, -498.0f, 4791.9f}, -60.0f},
    {{{-2991.5f, -3142.0f, -3240.0f}, {-3288.5f, -3142.0f, -3240.0f}, {-3298.5f, -3142.0f, -3350.0f}, {-2981.5f, -3142.0f, -3350.0f}}, {3418.5f, -150.0f, 2074.5f}, {3121.5f, -150.0f, 2074.5f}, 0.0f},
};
extern "C" const WarpZoneSource g_warpSets_c6_alt[4] = {{g_warpZones_c6_alt_0, 2}, {g_warpZones_c6_alt_1, 2}, {g_warpZones_c6_alt_2, 2}, {g_warpZones_c6_alt_3, 2}};
extern "C" const WarpNode g_dashZones_c6_alt_0[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode g_dashZones_c6_alt_1[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpNode g_dashZones_c6_alt_2[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5476.0f, -2741.0f, 4336.4f}, {-5317.4f, -2741.0f, 4575.9f}, {-6179.0f, -2741.0f, 5097.0f}, {-6338.0f, -2741.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -60.0f},
    {{{-3299.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -2740.0f}, {-3299.0f, 205.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode g_dashZones_c6_alt_3[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-3299.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -2740.0f}, {-3299.0f, -3142.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-5815.0f, -498.0f, 4525.0f}, {-5660.0f, -498.0f, 4787.0f}, {-6179.0f, -498.0f, 5097.0f}, {-6338.0f, -498.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 120.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpZoneSource g_dashSets_c6_alt[4] = {{g_dashZones_c6_alt_0, 4}, {g_dashZones_c6_alt_1, 4}, {g_dashZones_c6_alt_2, 4}, {g_dashZones_c6_alt_3, 4}};
extern "C" const WarpNode g_warpZones_c4_2[2] = {
    {{{-768.5f, 74.0f, 190.0f}, {-768.5f, 74.0f, -110.0f}, {-668.5f, 74.0f, -120.0f}, {-668.5f, 74.0f, 200.0f}}, {10150.0f, 0.0f, 800.0f}, {9850.0f, 0.0f, 800.0f}, 90.0f},
    {{{9987.0f, 0.0f, -9700.0f}, {9687.0f, 0.0f, -9700.0f}, {9677.0f, 0.0f, -9800.0f}, {9997.0f, 0.0f, -9800.0f}}, {-3777.0f, 300.0f, -6828.5f}, {-3479.5f, 300.0f, -6790.0f}, 172.7f},
};
extern "C" const WarpNode g_warpZones_c4_3[2] = {
    {{{-3479.5f, 300.0f, -6790.0f}, {-3777.0f, 300.0f, -6828.0f}, {-3774.0f, 300.0f, -6928.0f}, {-3456.5f, 300.0f, -6888.0f}}, {9687.0f, 0.0f, -9700.0f}, {9987.0f, 0.0f, -9700.0f}, -172.0f},
    {{{9850.0f, 0.0f, 800.0f}, {10150.0f, 0.0f, 800.0f}, {10160.0f, 0.0f, 900.0f}, {9840.0f, 0.0f, 900.0f}}, {-768.5f, 74.0f, -110.0f}, {-768.5f, 74.0f, 190.0f}, -90.0f},
};
extern "C" const WarpZoneSource g_warpSets_c4[4] = {{0, -1}, {0, -1}, {g_warpZones_c4_2, 2}, {g_warpZones_c4_3, 2}};
extern "C" const WarpNode g_dashZones_c4_2[4] = {
    {{{-3774.4f, 0.0f, -6928.8f}, {-3456.8f, 0.0f, -6888.1f}, {-3533.2f, 0.0f, -6293.0f}, {-3850.5f, 0.0f, -6333.6f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -7.3f},
    {{{9675.5f, 0.0f, -9200.0f}, {9675.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-1268.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, 200.0f}, {-1268.5f, 0.0f, 200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{9840.0f, 0.0f, 900.0f}, {9840.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 900.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpNode g_dashZones_c4_3[4] = {
    {{{-3774.4f, 0.0f, -6928.8f}, {-3456.8f, 0.0f, -6888.1f}, {-3533.2f, 0.0f, -6293.0f}, {-3850.5f, 0.0f, -6333.6f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 172.7f},
    {{{9675.5f, 0.0f, -9200.0f}, {9675.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-1268.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, 200.0f}, {-1268.5f, 0.0f, 200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{9840.0f, 0.0f, 900.0f}, {9840.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 900.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpZoneSource g_dashSets_c4[4] = {{0, -1}, {0, -1}, {g_dashZones_c4_2, 4}, {g_dashZones_c4_3, 4}};
extern "C" const WarpNode g_warpZones_c7_0[1] = {
    {{{-998.62f, 617.16f, -22510.2f}, {-1292.94f, 617.16f, -22510.2f}, {-1302.94f, 617.16f, -22610.2f}, {-988.62f, 617.16f, -22610.2f}}, {-1518.95f, 1461.47f, 575.07f}, {-1764.24f, 1461.47f, 412.4f}, -33.55f},
};
extern "C" const WarpNode g_warpZones_c7_1[1] = {
    {{{-1764.24f, 1461.47f, 412.4f}, {-1518.95f, 1461.47f, 575.07f}, {-1565.88f, 1461.47f, 663.94f}, {-1827.84f, 1461.47f, 490.22f}}, {-1292.94f, 617.16f, -22510.2f}, {-998.62f, 617.16f, -22510.2f}, 33.55f},
};
extern "C" const WarpNode g_warpZones_c7_2[1] = {
    {{{-5201.62f, 476.88f, -2247.21f}, {-4962.9f, 476.88f, -2075.04f}, {-5013.29f, 476.88f, -1988.09f}, {-5268.22f, 476.88f, -2171.95f}}, {777.81f, 1461.47f, 412.4f}, {532.52f, 1461.47f, 575.07f}, -110.85f},
};
extern "C" const WarpNode g_warpZones_c7_3[1] = {
    {{{532.52f, 1461.47f, 575.07f}, {777.81f, 1461.47f, 412.4f}, {841.41f, 1461.47f, 490.22f}, {579.45f, 1461.47f, 663.94f}}, {-4962.9f, 476.88f, -2075.04f}, {-5201.62f, 476.88f, -2247.21f}, 110.85f},
};
extern "C" const WarpZoneSource g_warpSets_c7[4] = {{g_warpZones_c7_0, 1}, {g_warpZones_c7_1, 1}, {g_warpZones_c7_2, 1}, {g_warpZones_c7_3, 1}};
extern "C" const WarpNode g_dashZones_c7_0[2] = {
    {{{-1302.94f, 0.0f, -22010.1f}, {-1302.94f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22010.1f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-1234.28f, 0.0f, 163.89f}, {-1565.88f, 0.0f, 663.94f}, {-1827.84f, 0.0f, 490.22f}, {-1496.24f, 0.0f, -9.83f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 146.45f},
};
extern "C" const WarpNode g_dashZones_c7_1[2] = {
    {{{-1234.28f, 0.0f, 163.89f}, {-1565.88f, 0.0f, 663.94f}, {-1827.84f, 0.0f, 490.22f}, {-1496.24f, 0.0f, -9.83f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 326.45f},
    {{{-1302.94f, 0.0f, -22010.1f}, {-1302.94f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22010.1f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode g_dashZones_c7_2[2] = {
    {{{-4662.31f, 0.0f, -2474.73f}, {-5013.29f, 0.0f, -1988.09f}, {-5268.22f, 0.0f, -2171.95f}, {-4917.25f, 0.0f, -2658.59f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 324.2f},
    {{{509.81f, 0.0f, -9.83f}, {841.41f, 0.0f, 490.22f}, {579.45f, 0.0f, 663.94f}, {247.85f, 0.0f, 163.89f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 213.55f},
};
extern "C" const WarpNode g_dashZones_c7_3[2] = {
    {{{509.81f, 0.0f, -9.83f}, {841.41f, 0.0f, 490.22f}, {579.45f, 0.0f, 663.94f}, {247.85f, 0.0f, 163.89f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 33.55f},
    {{{-4662.31f, 0.0f, -2474.73f}, {-5013.29f, 0.0f, -1988.09f}, {-5268.22f, 0.0f, -2171.95f}, {-4917.25f, 0.0f, -2658.59f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 144.2f},
};
extern "C" const WarpZoneSource g_dashSets_c7[4] = {{g_dashZones_c7_0, 2}, {g_dashZones_c7_1, 2}, {g_dashZones_c7_2, 2}, {g_dashZones_c7_3, 2}};
static const WarpZoneSource *const warpTable[17][2] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {g_warpSets_c4, g_warpSets_c4}, {0, 0}, {g_warpSets_c6, g_warpSets_c6_alt}, {g_warpSets_c7, g_warpSets_c7}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {g_warpSets_c6, g_warpSets_c6_alt}, {g_warpSets_c7, g_warpSets_c7}, {0, 0}};
static const WarpZoneSource *const dashTable[17][2] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {g_dashSets_c4, g_dashSets_c4}, {0, 0}, {g_dashSets_c6, g_dashSets_c6_alt}, {g_dashSets_c7, g_dashSets_c7}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {g_dashSets_c6, g_dashSets_c6_alt}, {g_dashSets_c7, g_dashSets_c7}, {0, 0}};

extern "C" {
/* --- forward decls --- */
void WarpDashMgr_Cleanup();

} /* extern "C" */
extern "C" void WarpZone_GetOBBYaw(WarpDashMgr *mgr, int zone, float *yaw);

/* Precompute the zone's edge vectors, `normal` (the first edge as a unit
 * vector, the axis PlaneDistance measures along) and the unit exit
 * direction from exitPos to exitAim. */
WarpZone::WarpZone(const WarpNode *n) : node(n) {
    int i;
    for (i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        edge[i].x = node->corner[j].x - node->corner[i].x;
        edge[i].y = node->corner[j].y - node->corner[i].y;
        edge[i].z = node->corner[j].z - node->corner[i].z;
    }
    SetVec(&normal, edge[0].x, edge[0].y, edge[0].z);
    normal.Normalize();
    dir.x = node->exitAim.x - node->exitPos.x;
    dir.y = node->exitAim.y - node->exitPos.y;
    dir.z = node->exitAim.z - node->exitPos.z;
    dir.Normalize();
}

unsigned char clWarpAutoRun::HasZone() {
    return zone != -1;
}

inline WarpDashMgr::~WarpDashMgr() {}

unsigned char clWarpAutoRun::CheckEntry(float x, float y, float z) {
    WarpDashMgr *mgr = WarpDashMgr_GetInstance(mgrId);
    if (mgr == 0) {
        return 0;
    }
    int found = WarpZone_FindContainingOBB(mgr, x, y, z);
    zone = found;
    return found != -1;
}

void clWarpAutoRun::OnEnter(float x, float y, float z, float yaw, float vx, float vy, float vz) {
    this->timer = 5.0f;
    this->vel.Set(vx, vy, vz);
    this->state = WARPRUN_DRIVING;
}

/* The auto-run's velocity for this frame: one unit more along yawTarget,
 * capped at length 100, and the current heading. 0 when no zone is set. */
int clWarpAutoRun::getParam(float *vx, float *vy, float *vz, float *yaw) {
    WarpDashMgr *mgr;
    int zone;
    float len;

    zone = this->zone;
    if (zone == -1) {
        return 0;
    }
    mgr = WarpDashMgr_GetInstance(this->mgrId);
    if (mgr != 0) {
        this->vel.x += sinf(0.017453292519943295 * this->yawTarget);
        this->vel.z += cosf(0.017453292519943295 * this->yawTarget);
    } else {
        DebugPrintf("error clWarpAutoRun::getParam %d\n", zone);
        return 0;
    }
    len = this->vel.Length();
    if (len > 100.0f) {
        this->vel.Scale(100.0f / len);
    }
    *vx = this->vel.x;
    *vy = this->vel.y;
    *vz = this->vel.z;
    *yaw = this->yaw;
    return 1;
}

/* One frame of the auto-run: until `timer` runs out turn the kart's heading
 * `yaw` 5% of the way to the dash zone's exit yaw per frame. Returns the
 * WARPRUN_* state (ENDED on the frame driving stops). */
int clWarpAutoRun::ProcessAutoRun(float x, float y, float z, float yaw) {
    WarpDashMgr *mgr;
    float angle;
    float diff;
    float step;
    mgr = WarpDashMgr_GetInstance(this->mgrId);
    if (mgr == 0 || this->timer <= 0.0f || this->zone == -1) {
        this->vel.x = 0.0f;
        this->vel.y = 0.0f;
        this->vel.z = 0.0f;
        if (this->state == WARPRUN_DRIVING) {
            this->state = WARPRUN_ENDED;
        } else {
            this->state = WARPRUN_IDLE;
        }
        return this->state;
    }
    this->timer -= 0.016666668f;
    WarpZone_GetOBBYaw(mgr, this->zone, &this->yaw);
    this->yawTarget = this->yaw;
    angle = yaw;
    if (angle > 0.0f) {
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
    } else if (angle < 0.0f) {
        while (angle < 0.0f) {
            angle += 360.0f;
        }
    }
    diff = this->yaw - angle;
    if (diff > 180.0f) {
        diff -= 360.0f;
    } else if (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        step = (float)__fabs(diff) * 0.05f;
        angle += step;
        if (this->yaw < angle) {
            angle = this->yaw;
        }
    } else {
        step = (float)__fabs(diff) * 0.05f;
        angle -= step;
        if (this->yaw > angle) {
            angle = this->yaw;
        }
    }
    this->yaw = angle;
    return WARPRUN_DRIVING;
}

/* `index` is a char: the constructor is scheduled as if the bool went through
 * one (assigned directly, or through an int or unsigned char, the first
 * stores come in another order). */
clWarpAutoRun::clWarpAutoRun(bool id) {
    char index = id;
    state = WARPRUN_IDLE;
    zone = -1;
    timer = 0.0f;
    mgrId = index;
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
}

clWarpAutoRun::~clWarpAutoRun() {}

extern "C" WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char course, unsigned char reverse, unsigned char id) {
    if (g_warpDashMgrs[id != 0] == 0) {
        g_warpDashMgrs[id != 0] = new WarpDashMgr(cup, course, reverse, id);
    }
    return g_warpDashMgrs[id != 0];
}

WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id) {
    return g_warpDashMgrs[id != 0];
}

extern "C" void WarpDashMgr_Cleanup() {
    for (int i = 0; i < 2; i++) {
        delete g_warpDashMgrs[i];
        g_warpDashMgrs[i] = 0;
    }
}


/* Whether p is inside the zone's quad seen from above (inside all four
 * edges). */
inline bool WarpZone::WarpZone_Contains(const Vec3c &p) const {
    float dx = p.x - node->corner[1].x;
    float dz = p.z - node->corner[1].z;
    if (-dz * edge[0].x + dx * edge[0].z > 0.0f) {
        return false;
    }
    if (-dz * edge[1].x + dx * edge[1].z > 0.0f) {
        return false;
    }
    dx = p.x - node->corner[3].x;
    dz = p.z - node->corner[3].z;
    if (-dz * edge[2].x + dx * edge[2].z > 0.0f) {
        return false;
    }
    if (-dz * edge[3].x + dx * edge[3].z > 0.0f) {
        return false;
    }
    return true;
}


static inline float WarpVec_Dot(const Vec3c &a, const Vec &b) {
    float x = a.x * b.x;
    float y = a.y * b.y;
    float z = a.z * b.z;
    return z + (x + y);
}

inline float WarpZone::PlaneDistance(float x, float y, float z) const {
    Vec3c p(x, y, z);
    p.x -= node->corner[0].x;
    p.y -= node->corner[0].y;
    p.z -= node->corner[0].z;
    return WarpVec_Dot(p, normal);
}


/* The warp zone containing (x, z), or -1 (also when disabled). */
extern "C" int WarpZone_FindContaining(WarpDashMgr *mgr, float x, float y, float z) {
    if (!mgr->enabled) {
        return -1;
    }
    if ((int)mgr->zones.size() <= 0) {
        return -1;
    }
    Vec3c p(x, y, z);
    for (int i = 0; i < (int)mgr->zones.size(); i++) {
        if (mgr->zones[i].WarpZone_Contains(p) == true) {
            return i;
        }
    }
    return -1;
}

/* Where a kart at (x, y, z) in warp zone `zone` comes out: the zone's exit
 * point moved along its direction by the kart's distance from the zone's
 * plane, and the exit yaw. */
extern "C" void WarpZone_CalcExitPosition(WarpDashMgr *mgr, int zone, float *ox, float *oy, float *oz, float *yaw, float x, float y, float z) {
    if (mgr->enabled) {
        if (zone == -1) {
            DebugPrintf("no warp id\n");
        } else {
            const WarpZone *wz = &mgr->zones[zone];
            float t = wz->PlaneDistance(x, y, z);
            Vec3c d(wz->dir.x, wz->dir.y, wz->dir.z);
            d.x *= t;
            d.y *= t;
            d.z *= t;
            *ox = d.x + wz->node->exitPos.x;
            *oy = d.y + wz->node->exitPos.y;
            *oz = d.z + wz->node->exitPos.z;
            *yaw = wz->node->exitYaw;
        }
    }
}

/* The dash zone containing (x, z), or -1 (also when disabled). */
extern "C" int WarpZone_FindContainingOBB(WarpDashMgr *mgr, float x, float y, float z) {
    if (!mgr->enabled) {
        return -1;
    }
    if ((int)mgr->obbs.size() <= 0) {
        return -1;
    }
    Vec3c p(x, y, z);
    for (int i = 0; i < (int)mgr->obbs.size(); i++) {
        if (mgr->obbs[i].WarpZone_Contains(p) == true) {
            return i;
        }
    }
    return -1;
}

/* Only ProcessAutoRun calls this and expands it there, so the linker drops
 * this copy; it is generated first of the four, which is why "no dash id"
 * precedes "no warp id" in .rodata. */
extern "C" void WarpZone_GetOBBYaw(WarpDashMgr *mgr, int zone, float *yaw) {
    if (mgr->enabled) {
        if (zone == -1) {
            DebugPrintf("no dash id\n");
        } else {
            *yaw = mgr->obbs[zone].node->exitYaw;
        }
    }
}

WarpDashMgr::WarpDashMgr(int course, unsigned char first, unsigned char second, unsigned char alternate) :
    enabled(0) {
    const WarpZoneSource *table = warpTable[course][alternate != 0];
    if (table) {
        int index = 0;
        if (!first) {
            index = 2;
        }
        if (second == 1) {
            ++index;
        }
        const WarpNode *nodes = table[index].zones;
        int count = table[index].count;
        if (nodes) {
            DebugPrintf("create warp offset %d member %d\n", index, count);
            zones.reserve(count);
            for (int i = 0; i < count; ++i) {
                WarpZone value(&nodes[i]);
                zones.push_back(value);
            }
        }
    }
    table = dashTable[course][alternate != 0];
    if (table) {
        int index = 0;
        if (!first) {
            index = 2;
        }
        if (second == 1) {
            ++index;
        }
        const WarpNode *nodes = table[index].zones;
        int count = table[index].count;
        if (nodes) {
            DebugPrintf("create dash offset %d member %d\n", index, count);
            obbs.reserve(count);
            for (int i = 0; i < count; ++i) {
                WarpZone value(&nodes[i]);
                obbs.push_back(value);
            }
        }
    }
    enabled = 1;
}
