/*
 * Warp/dash manager (0x800A8D34..0x800A9D84): the per-course zone tables and
 * the manager constructor, the zone queries, the auto-run after a warp, and
 * the zone constructor. One TU: text, extab and the rodata the queries print
 * from are contiguous. -sym on puts the out-of-line copies of the inline
 * destructors (defined in the headers) after the file's own functions.
 */
#include "game/types/c_region.h"
C_REGION_BEGIN

extern void DebugPrintf(const char *fmt, ...);
extern void MemoryManager_TimedFree(void *);
extern double cos(double);
extern double sin(double);

extern const char lbl_80328468[];
extern const char lbl_80328474[];
extern const char lbl_80328480[];

#include "game/MathInline.h"

/* Course-side warp node: four ground corners plus entry/exit points. */
typedef struct WarpNode {
    Vec3f corner[4]; /* 0x00 */
    Vec3f exitPos;   /* 0x30 */
    Vec3f exitAim;   /* 0x3C */
    float speed;     /* 0x48 */
} WarpNode;

typedef struct WarpAutoRun {
    int state;           /* 0x00 */
    int zone;            /* 0x04 */
    float timer;         /* 0x08 */
    float yaw;           /* 0x0C */
    float yawTarget;     /* 0x10 */
    Vec3f vel;           /* 0x14 */
    unsigned char mgrId; /* 0x20 */
} WarpAutoRun;

C_REGION_END
#pragma cplusplus on
#include "game/types/WarpZone.h"
#include "game/types/WarpZoneVectorStorage.h"

#include "game/WarpDashMgr.h"

extern "C" {
void WarpZoneVector_Reserve(WarpZoneVectorStorage *, unsigned long);
void WarpZoneVector_Insert(WarpZoneVectorStorage *, WarpZone *, unsigned long, const WarpZone *);
}

typedef struct WarpDashMgr WarpDashMgr;
/* The two dash managers; an explicit zero initialiser keeps it in .sdata. */
#pragma explicit_zero_data on
extern "C" WarpDashMgr *g_warpDashMgrs[2] = { 0, 0 };
#pragma explicit_zero_data reset

/* .rodata 0x80326CB0..0x803284C0: per-course warp/dash zone tables. The
 * constructor addresses them from the section anchor, so they live here. */
extern "C" const WarpNode WarpDashMgr_Init_rodata_80326CB0[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-6970.0f, 0.0f, -1851.5f}, {-6970.0f, 0.0f, -2148.0f}, 90.0f},
    {{{-5556.0f, -200.0f, 5186.5f}, {-5556.0f, -200.0f, 5483.5f}, {-5666.0f, -200.0f, 5493.5f}, {-5666.0f, -200.0f, 5176.5f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 90.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80326D48[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-5606.0f, -200.0f, 5483.5f}, {-5606.0f, -200.0f, 5186.0f}, -90.0f},
    {{{-6920.0f, 0.0f, -2148.5f}, {-6920.0f, 0.0f, -1851.5f}, {-7030.0f, 0.0f, -1841.5f}, {-7030.0f, 0.0f, -2158.5f}}, {3418.5f, -150.0f, 2074.0f}, {3121.5f, -150.0f, 2074.0f}, -90.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80326DE0[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-3288.5f, 205.0f, -3450.5f}, {-2991.5f, 205.0f, -3450.0f}, 0.0f},
    {{{-6254.6f, -2741.0f, 4791.9f}, {-6106.1f, -2741.0f, 5049.1f}, {-6196.3f, -2741.0f, 5112.7f}, {-6354.9f, -2741.0f, 4838.2f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 60.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80326E78[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-6106.1f, -498.0f, 5049.1f}, {-6254.6f, -498.0f, 4791.9f}, -60.0f},
    {{{-2991.5f, -3142.0f, -3240.0f}, {-3288.5f, -3142.0f, -3240.0f}, {-3298.5f, -3142.0f, -3350.0f}, {-2981.5f, -3142.0f, -3350.0f}}, {3418.5f, -150.0f, 2074.5f}, {3121.5f, -150.0f, 2074.5f}, 0.0f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80326F10[4] = {{WarpDashMgr_Init_rodata_80326CB0, 2}, {WarpDashMgr_Init_rodata_80326D48, 2}, {WarpDashMgr_Init_rodata_80326DE0, 2}, {WarpDashMgr_Init_rodata_80326E78, 2}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80326F30[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327060[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327190[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5818.0f, -2741.0f, 4525.0f}, {-5661.0f, -2741.0f, 4790.0f}, {-6179.0f, -2741.0f, 5097.0f}, {-6338.0f, -2741.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -60.0f},
    {{{-3299.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -2740.0f}, {-3299.0f, 205.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_803272C0[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-3299.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -2740.0f}, {-3299.0f, -3142.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-5815.0f, -498.0f, 4525.0f}, {-5660.0f, -498.0f, 4787.0f}, {-6179.0f, -498.0f, 5097.0f}, {-6338.0f, -498.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 120.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_803273F0[4] = {{WarpDashMgr_Init_rodata_80326F30, 4}, {WarpDashMgr_Init_rodata_80327060, 4}, {WarpDashMgr_Init_rodata_80327190, 4}, {WarpDashMgr_Init_rodata_803272C0, 4}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327410[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-6970.0f, 0.0f, -1851.5f}, {-6970.0f, 0.0f, -2148.0f}, 90.0f},
    {{{-5556.0f, -200.0f, 5186.5f}, {-5556.0f, -200.0f, 5483.5f}, {-5666.0f, -200.0f, 5493.5f}, {-5666.0f, -200.0f, 5176.5f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 90.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_803274A8[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-5606.0f, -200.0f, 5483.5f}, {-5606.0f, -200.0f, 5186.0f}, -90.0f},
    {{{-6920.0f, 0.0f, -2148.5f}, {-6920.0f, 0.0f, -1851.5f}, {-7030.0f, 0.0f, -1841.5f}, {-7030.0f, 0.0f, -2158.5f}}, {3418.5f, -150.0f, 2074.0f}, {3121.5f, -150.0f, 2074.0f}, -90.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327540[2] = {
    {{{3121.5f, -150.0f, 2024.5f}, {3418.5f, -150.0f, 2024.5f}, {3428.5f, -150.0f, 2134.5f}, {3111.5f, -150.0f, 2134.5f}}, {-3288.5f, 205.0f, -3450.5f}, {-2991.5f, 205.0f, -3450.0f}, 0.0f},
    {{{-6254.6f, -2741.0f, 4791.9f}, {-6106.1f, -2741.0f, 5049.1f}, {-6196.3f, -2741.0f, 5112.7f}, {-6354.9f, -2741.0f, 4838.2f}}, {3841.5f, 300.0f, -1790.0f}, {4138.5f, 300.0f, -1790.0f}, 60.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_803275D8[2] = {
    {{{4138.5f, 300.0f, -1740.0f}, {3841.5f, 300.0f, -1740.0f}, {3831.5f, 300.0f, -1850.0f}, {4148.5f, 300.0f, -1850.0f}}, {-6106.1f, -498.0f, 5049.1f}, {-6254.6f, -498.0f, 4791.9f}, -60.0f},
    {{{-2991.5f, -3142.0f, -3240.0f}, {-3288.5f, -3142.0f, -3240.0f}, {-3298.5f, -3142.0f, -3350.0f}, {-2981.5f, -3142.0f, -3350.0f}}, {3418.5f, -150.0f, 2074.5f}, {3121.5f, -150.0f, 2074.5f}, 0.0f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327670[4] = {{WarpDashMgr_Init_rodata_80327410, 2}, {WarpDashMgr_Init_rodata_803274A8, 2}, {WarpDashMgr_Init_rodata_80327540, 2}, {WarpDashMgr_Init_rodata_803275D8, 2}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327690[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_803277C0[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-7020.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -2159.0f}, {-6420.0f, 0.0f, -1841.0f}, {-7020.0f, 0.0f, -1841.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{-5656.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5176.0f}, {-5056.0f, -200.0f, 5494.0f}, {-5656.0f, -200.0f, 5494.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_803278F0[4] = {
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-5476.0f, -2741.0f, 4336.4f}, {-5317.4f, -2741.0f, 4575.9f}, {-6179.0f, -2741.0f, 5097.0f}, {-6338.0f, -2741.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -60.0f},
    {{{-3299.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -3500.0f}, {-2981.0f, 205.0f, -2740.0f}, {-3299.0f, 205.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327A20[4] = {
    {{{3831.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1841.0f}, {4149.0f, 300.0f, -1240.0f}, {3831.0f, 300.0f, -1240.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-3299.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -3420.0f}, {-2981.0f, -3142.0f, -2740.0f}, {-3299.0f, -3142.0f, -2740.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-5815.0f, -498.0f, 4525.0f}, {-5660.0f, -498.0f, 4787.0f}, {-6179.0f, -498.0f, 5097.0f}, {-6338.0f, -498.0f, 4829.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 120.0f},
    {{{3111.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 1524.0f}, {3429.0f, -150.0f, 2124.0f}, {3111.0f, -150.0f, 2124.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327B50[4] = {{WarpDashMgr_Init_rodata_80327690, 4}, {WarpDashMgr_Init_rodata_803277C0, 4}, {WarpDashMgr_Init_rodata_803278F0, 4}, {WarpDashMgr_Init_rodata_80327A20, 4}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327B70[2] = {
    {{{-768.5f, 74.0f, 190.0f}, {-768.5f, 74.0f, -110.0f}, {-668.5f, 74.0f, -120.0f}, {-668.5f, 74.0f, 200.0f}}, {10150.0f, 0.0f, 800.0f}, {9850.0f, 0.0f, 800.0f}, 90.0f},
    {{{9987.0f, 0.0f, -9700.0f}, {9687.0f, 0.0f, -9700.0f}, {9677.0f, 0.0f, -9800.0f}, {9997.0f, 0.0f, -9800.0f}}, {-3777.0f, 300.0f, -6828.5f}, {-3479.5f, 300.0f, -6790.0f}, 172.7f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327C08[2] = {
    {{{-3479.5f, 300.0f, -6790.0f}, {-3777.0f, 300.0f, -6828.0f}, {-3774.0f, 300.0f, -6928.0f}, {-3456.5f, 300.0f, -6888.0f}}, {9687.0f, 0.0f, -9700.0f}, {9987.0f, 0.0f, -9700.0f}, -172.0f},
    {{{9850.0f, 0.0f, 800.0f}, {10150.0f, 0.0f, 800.0f}, {10160.0f, 0.0f, 900.0f}, {9840.0f, 0.0f, 900.0f}}, {-768.5f, 74.0f, -110.0f}, {-768.5f, 74.0f, 190.0f}, -90.0f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327CA0[4] = {{0, -1}, {0, -1}, {WarpDashMgr_Init_rodata_80327B70, 2}, {WarpDashMgr_Init_rodata_80327C08, 2}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327CC0[4] = {
    {{{-3774.4f, 0.0f, -6928.8f}, {-3456.8f, 0.0f, -6888.1f}, {-3533.2f, 0.0f, -6293.0f}, {-3850.5f, 0.0f, -6333.6f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -7.3f},
    {{{9675.5f, 0.0f, -9200.0f}, {9675.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-1268.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, 200.0f}, {-1268.5f, 0.0f, 200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 90.0f},
    {{{9840.0f, 0.0f, 900.0f}, {9840.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 900.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327DF0[4] = {
    {{{-3774.4f, 0.0f, -6928.8f}, {-3456.8f, 0.0f, -6888.1f}, {-3533.2f, 0.0f, -6293.0f}, {-3850.5f, 0.0f, -6333.6f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 172.7f},
    {{{9675.5f, 0.0f, -9200.0f}, {9675.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9800.0f}, {9998.5f, 0.0f, -9200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
    {{{-1268.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, -120.0f}, {-668.5f, 0.0f, 200.0f}, {-1268.5f, 0.0f, 200.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, -90.0f},
    {{{9840.0f, 0.0f, 900.0f}, {9840.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 300.0f}, {10160.0f, 0.0f, 900.0f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327F20[4] = {{0, -1}, {0, -1}, {WarpDashMgr_Init_rodata_80327CC0, 4}, {WarpDashMgr_Init_rodata_80327DF0, 4}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327F40[1] = {
    {{{-998.62f, 617.16f, -22510.2f}, {-1292.94f, 617.16f, -22510.2f}, {-1302.94f, 617.16f, -22610.2f}, {-988.62f, 617.16f, -22610.2f}}, {-1518.95f, 1461.47f, 575.07f}, {-1764.24f, 1461.47f, 412.4f}, -33.55f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327F8C[1] = {
    {{{-1764.24f, 1461.47f, 412.4f}, {-1518.95f, 1461.47f, 575.07f}, {-1565.88f, 1461.47f, 663.94f}, {-1827.84f, 1461.47f, 490.22f}}, {-1292.94f, 617.16f, -22510.2f}, {-998.62f, 617.16f, -22510.2f}, 33.55f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80327FD8[1] = {
    {{{-5201.62f, 476.88f, -2247.21f}, {-4962.9f, 476.88f, -2075.04f}, {-5013.29f, 476.88f, -1988.09f}, {-5268.22f, 476.88f, -2171.95f}}, {777.81f, 1461.47f, 412.4f}, {532.52f, 1461.47f, 575.07f}, -110.85f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80328024[1] = {
    {{{532.52f, 1461.47f, 575.07f}, {777.81f, 1461.47f, 412.4f}, {841.41f, 1461.47f, 490.22f}, {579.45f, 1461.47f, 663.94f}}, {-4962.9f, 476.88f, -2075.04f}, {-5201.62f, 476.88f, -2247.21f}, 110.85f},
};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80328070[4] = {{WarpDashMgr_Init_rodata_80327F40, 1}, {WarpDashMgr_Init_rodata_80327F8C, 1}, {WarpDashMgr_Init_rodata_80327FD8, 1}, {WarpDashMgr_Init_rodata_80328024, 1}};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80328090[2] = {
    {{{-1302.94f, 0.0f, -22010.1f}, {-1302.94f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22010.1f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 180.0f},
    {{{-1234.28f, 0.0f, 163.89f}, {-1565.88f, 0.0f, 663.94f}, {-1827.84f, 0.0f, 490.22f}, {-1496.24f, 0.0f, -9.83f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 146.45f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80328128[2] = {
    {{{-1234.28f, 0.0f, 163.89f}, {-1565.88f, 0.0f, 663.94f}, {-1827.84f, 0.0f, 490.22f}, {-1496.24f, 0.0f, -9.83f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 326.45f},
    {{{-1302.94f, 0.0f, -22010.1f}, {-1302.94f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22610.2f}, {-988.62f, 0.0f, -22010.1f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0.0f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_803281C0[2] = {
    {{{-4662.31f, 0.0f, -2474.73f}, {-5013.29f, 0.0f, -1988.09f}, {-5268.22f, 0.0f, -2171.95f}, {-4917.25f, 0.0f, -2658.59f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 324.2f},
    {{{509.81f, 0.0f, -9.83f}, {841.41f, 0.0f, 490.22f}, {579.45f, 0.0f, 663.94f}, {247.85f, 0.0f, 163.89f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 213.55f},
};
extern "C" const WarpNode WarpDashMgr_Init_rodata_80328258[2] = {
    {{{509.81f, 0.0f, -9.83f}, {841.41f, 0.0f, 490.22f}, {579.45f, 0.0f, 663.94f}, {247.85f, 0.0f, 163.89f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 33.55f},
    {{{-4662.31f, 0.0f, -2474.73f}, {-5013.29f, 0.0f, -1988.09f}, {-5268.22f, 0.0f, -2171.95f}, {-4917.25f, 0.0f, -2658.59f}}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 144.2f},
};
extern "C" const WarpZoneSource lbl_803282F0[4] = {{WarpDashMgr_Init_rodata_80328090, 2}, {WarpDashMgr_Init_rodata_80328128, 2}, {WarpDashMgr_Init_rodata_803281C0, 2}, {WarpDashMgr_Init_rodata_80328258, 2}};
static const WarpZoneSource *const warpTable[17][2] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {WarpDashMgr_Init_rodata_80327CA0, WarpDashMgr_Init_rodata_80327CA0}, {0, 0}, {WarpDashMgr_Init_rodata_80326F10, WarpDashMgr_Init_rodata_80327670}, {WarpDashMgr_Init_rodata_80328070, WarpDashMgr_Init_rodata_80328070}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {WarpDashMgr_Init_rodata_80326F10, WarpDashMgr_Init_rodata_80327670}, {WarpDashMgr_Init_rodata_80328070, WarpDashMgr_Init_rodata_80328070}, {0, 0}};
static const WarpZoneSource *const dashTable[17][2] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {WarpDashMgr_Init_rodata_80327F20, WarpDashMgr_Init_rodata_80327F20}, {0, 0}, {WarpDashMgr_Init_rodata_803273F0, WarpDashMgr_Init_rodata_80327B50}, {lbl_803282F0, lbl_803282F0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {WarpDashMgr_Init_rodata_803273F0, WarpDashMgr_Init_rodata_80327B50}, {lbl_803282F0, lbl_803282F0}, {0, 0}};
static const char warpFmt[] = "create warp offset %d member %d\n";
static const char dashFmt[] = "create dash offset %d member %d\n";
extern "C" const char lbl_80328468[] = "no dash id\n";
extern "C" const char lbl_80328474[] = "no warp id\n";
extern "C" const char lbl_80328480[] = "error clWarpAutoRun::getParam %d\n";
extern "C" const char lbl_803284A4[] = "vector::insert length error";

WarpDashMgr::WarpDashMgr(int course, unsigned char first, unsigned char second, unsigned char alternate) : enabled(0) {
    const WarpZoneSource *table = warpTable[course][alternate != 0];
    if (table) {
        int index = 0;
        if (!first) index = 2;
        if (second == 1) ++index;
        const WarpNode *nodes = table[index].zones;
        int count = table[index].count;
        if (nodes) {
            DebugPrintf(warpFmt, index, count);
            WarpZoneVector_Reserve(&zones, count);
            for (int i = 0; i < count; ++i) {
                WarpZone value(&nodes[i]);
                WarpZoneVector_Insert(&zones, zones.data + zones.count, 1, &value);
            }
        }
    }
    table = dashTable[course][alternate != 0];
    if (table) {
        int index = 0;
        if (!first) index = 2;
        if (second == 1) ++index;
        const WarpNode *nodes = table[index].zones;
        int count = table[index].count;
        if (nodes) {
            DebugPrintf(dashFmt, index, count);
            WarpZoneVector_Reserve(&obbs, count);
            for (int i = 0; i < count; ++i) {
                WarpZone value(&nodes[i]);
                WarpZoneVector_Insert(&obbs, obbs.data + obbs.count, 1, &value);
            }
        }
    }
    enabled = 1;
}

extern "C" {
static inline void WarpZone_GetOBBSpeed(WarpDashMgr *mgr, int zone, float *speed) {
    if (mgr->enabled) {
        if (zone == -1) {
            DebugPrintf(lbl_80328468);
        } else {
            *speed = mgr->obbs[zone].node->speed;
        }
    }
}

}
#pragma cplusplus off
C_REGION_BEGIN
static inline float WarpAutoRun_sinf(float x) {
    return sin(x);
}

static inline float WarpAutoRun_cosf(float x) {
    return cos(x);
}

/* --- forward decls --- */
int WarpZone_FindContainingOBB(WarpDashMgr *mgr, float x, float y, float z);
void WarpZone_CalcExitPosition(WarpDashMgr *mgr, int zone, float *ox, float *oy, float *oz, float *speed, float x, float y, float z);
int WarpZone_FindContaining(WarpDashMgr *mgr, float x, float y, float z);
void WarpDashMgr_Cleanup(void);
WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id);
WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char course, unsigned char reverse, unsigned char id);
void *Free_IfOwnedShort(void *p, short flag);
void WarpAutoRun_Init(WarpAutoRun *self, unsigned char mgrId);
int DashZone_ProcessAutoRun(WarpAutoRun *self, float x, float y, float z, float yaw);
int WarpAutoRun_GetParam(WarpAutoRun *self, float *vx, float *vy, float *vz, float *yaw);
void WarpAutoRun_OnEnter(WarpAutoRun *self, float f1, float f2, float f3, float f4, float vx, float vy, float vz);
unsigned char WarpZone_CheckEntry(WarpAutoRun *self, float x, float y, float z);
int Field4NotMinusOne(WarpAutoRun *self);

C_REGION_END
#pragma cplusplus on
struct WarpVec {
    float x, y, z;
    WarpVec(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    ~WarpVec() {}
};

static inline float WarpVec_Dot(const WarpVec &a, const WarpPlainVector &b) {
    float x = a.x * b.x;
    float y = a.y * b.y;
    float z = a.z * b.z;
    return z + (x + y);
}

static inline float WarpZone_PlaneDistance(const WarpZone &zone, float x, float y, float z) {
    WarpVec p(x, y, z);
    p.x -= zone.node->corner[0].x;
    p.y -= zone.node->corner[0].y;
    p.z -= zone.node->corner[0].z;
    return WarpVec_Dot(p, zone.normal);
}

static inline bool WarpZone_Contains(const WarpZone &zone, const WarpVec &p) {
    float dx = p.x - zone.node->corner[1].x;
    float dz = p.z - zone.node->corner[1].z;
    if (-dz * zone.edge[0].x + dx * zone.edge[0].z > 0.0f) {
        return false;
    }
    if (-dz * zone.edge[1].x + dx * zone.edge[1].z > 0.0f) {
        return false;
    }
    dx = p.x - zone.node->corner[3].x;
    dz = p.z - zone.node->corner[3].z;
    if (-dz * zone.edge[2].x + dx * zone.edge[2].z > 0.0f) {
        return false;
    }
    if (-dz * zone.edge[3].x + dx * zone.edge[3].z > 0.0f) {
        return false;
    }
    return true;
}

extern "C" int WarpZone_FindContainingOBB(WarpDashMgr *mgr, float x, float y, float z) {
    if (!mgr->enabled) {
        return -1;
    }
    if (mgr->obbs.count <= 0) {
        return -1;
    }
    WarpVec p(x, y, z);
    for (int i = 0; i < mgr->obbs.count; i++) {
        if (WarpZone_Contains(mgr->obbs[i], p) == true) {
            return i;
        }
    }
    return -1;
}

extern "C" void WarpZone_CalcExitPosition(WarpDashMgr *mgr, int zone, float *ox, float *oy, float *oz, float *speed, float x, float y, float z) {
    if (mgr->enabled) {
        if (zone == -1) {
            DebugPrintf(lbl_80328474);
        } else {
            const WarpZone *wz = &mgr->zones[zone];
            float t = WarpZone_PlaneDistance(*wz, x, y, z);
            WarpVec d(wz->dir.x, wz->dir.y, wz->dir.z);
            d.x *= t;
            d.y *= t;
            d.z *= t;
            *ox = d.x + wz->node->exitPos.x;
            *oy = d.y + wz->node->exitPos.y;
            *oz = d.z + wz->node->exitPos.z;
            *speed = wz->node->speed;
        }
    }
}

extern "C" int WarpZone_FindContaining(WarpDashMgr *mgr, float x, float y, float z) {
    if (!mgr->enabled) {
        return -1;
    }
    if (mgr->zones.count <= 0) {
        return -1;
    }
    WarpVec p(x, y, z);
    for (int i = 0; i < mgr->zones.count; i++) {
        if (WarpZone_Contains(mgr->zones[i], p) == true) {
            return i;
        }
    }
    return -1;
}

inline WarpDashMgr::~WarpDashMgr() {}

extern "C" void WarpDashMgr_Cleanup(void) {
    for (int i = 0; i < 2; i++) {
        delete g_warpDashMgrs[i];
        g_warpDashMgrs[i] = 0;
    }
}
C_REGION_BEGIN

WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id) {
    return g_warpDashMgrs[id != 0];
}

C_REGION_END
extern "C" WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char course, unsigned char reverse, unsigned char id) {
    if (g_warpDashMgrs[id != 0] == 0) {
        g_warpDashMgrs[id != 0] = new WarpDashMgr(cup, course, reverse, id);
    }
    return g_warpDashMgrs[id != 0];
}
C_REGION_BEGIN

void *Free_IfOwnedShort(void *p, short flag) {
    if (p != 0 && flag > 0) {
        MemoryManager_TimedFree(p);
    }
    return p;
}

/* fakematch (scheduling 601): the target keeps the zero-float load between
 * the two r0 constants, which only the 601 scheduling model reproduces.
 * Natural code: the same body without the pragma. Retried 2026-12-04: the
 * natural body differs under GC/2.6, 1.3.2, 2.0, 2.5 and 2.7 alike. */
#pragma push
#pragma scheduling 601
void WarpAutoRun_Init(WarpAutoRun *self, unsigned char mgrId) {
    self->state = 0;
    self->zone = -1;
    self->timer = 0.0f;
    self->mgrId = mgrId;
    self->vel.x = 0.0f;
    self->vel.y = 0.0f;
    self->vel.z = 0.0f;
}
#pragma pop

int DashZone_ProcessAutoRun(WarpAutoRun *self, float x, float y, float z, float yaw) {
    WarpDashMgr *mgr;
    float angle;
    float diff;
    float step;
    mgr = WarpDashMgr_GetInstance(self->mgrId);
    if (mgr == 0 || self->timer <= 0.0f || self->zone == -1) {
        self->vel.x = 0.0f;
        self->vel.y = 0.0f;
        self->vel.z = 0.0f;
        if (self->state == 1) {
            self->state = 2;
        } else {
            self->state = 0;
        }
        return self->state;
    }
    self->timer -= 0.016666668f;
    WarpZone_GetOBBSpeed(mgr, self->zone, &self->yaw);
    self->yawTarget = self->yaw;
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
    diff = self->yaw - angle;
    if (diff > 180.0f) {
        diff -= 360.0f;
    } else if (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        step = (float)__fabs(diff) * 0.05f;
        angle += step;
        if (self->yaw < angle) {
            angle = self->yaw;
        }
    } else {
        step = (float)__fabs(diff) * 0.05f;
        angle -= step;
        if (self->yaw > angle) {
            angle = self->yaw;
        }
    }
    self->yaw = angle;
    return 1;
}

int WarpAutoRun_GetParam(WarpAutoRun *self, float *vx, float *vy, float *vz, float *yaw) {
    WarpDashMgr *mgr;
    int zone;
    float len;
    float scale;

    zone = self->zone;
    if (zone == -1) {
        return 0;
    }
    mgr = WarpDashMgr_GetInstance(self->mgrId);
    if (mgr != 0) {
        self->vel.x += WarpAutoRun_sinf(0.017453292519943295 * self->yawTarget);
        self->vel.z += WarpAutoRun_cosf(0.017453292519943295 * self->yawTarget);
    } else {
        DebugPrintf(lbl_80328480, zone);
        return 0;
    }
    len = MathInline_sqrtf(self->vel.x * self->vel.x + self->vel.y * self->vel.y + self->vel.z * self->vel.z);
    if (len > 100.0f) {
        scale = 100.0f / len;
        self->vel.x *= scale;
        self->vel.y *= scale;
        self->vel.z *= scale;
    }
    *vx = self->vel.x;
    *vy = self->vel.y;
    *vz = self->vel.z;
    *yaw = self->yaw;
    return 1;
}

void WarpAutoRun_OnEnter(WarpAutoRun *self, float f1, float f2, float f3, float f4, float vx, float vy, float vz) {
    self->timer = 5.0f;
    self->vel.x = vx;
    self->vel.y = vy;
    self->vel.z = vz;
    self->state = 1;
}

C_REGION_END
/* The manager must be a local of an inline function that is loaded straight
 * from the table (not through WarpDashMgr_GetInstance or an inline parameter)
 * and declared before `i`: that numbers it between the loop counter and the
 * zone pointer (r5 / r6 / r7). The search loop of WarpZone_FindContainingOBB is
 * written out here for the same reason. regalloc_patterns 50. */
static inline unsigned char WarpAutoRun_FindZone(WarpAutoRun *self, float x, float y, float z) {
    WarpDashMgr *mgr;
    int i;
    int zone;
    mgr = g_warpDashMgrs[self->mgrId != 0];
    if (mgr == 0) {
        return 0;
    }
    if (!mgr->enabled) {
        zone = -1;
    } else if (mgr->obbs.count <= 0) {
        zone = -1;
    } else {
        WarpVec p(x, y, z);
        for (i = 0; i < mgr->obbs.count; i++) {
            if (WarpZone_Contains(mgr->obbs[i], p) == true) {
                zone = i;
                goto done;
            }
        }
        zone = -1;
    }
done:
    self->zone = zone;
    return zone != -1;
}

extern "C" unsigned char WarpZone_CheckEntry(WarpAutoRun *self, float x, float y, float z) {
    return WarpAutoRun_FindZone(self, x, y, z);
}
C_REGION_BEGIN

int Field4NotMinusOne(WarpAutoRun *self) {
    return self->zone != -1;
}

C_REGION_END
static inline void WarpZone_SetVec(WarpPlainVector *v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void WarpZone_Normalize(WarpPlainVector *v) {
    float len = MathInline_sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (len <= 0.0f) {
        v->z = 0.0f;
        v->y = 0.0f;
        v->x = 0.0f;
    } else {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

WarpZone::WarpZone(const WarpNode *n) : node(n) {
    int i;
    for (i = 0; i < 4; i++) {
        int j = (i + 1) % 4;
        edge[i].x = node->corner[j].x - node->corner[i].x;
        edge[i].y = node->corner[j].y - node->corner[i].y;
        edge[i].z = node->corner[j].z - node->corner[i].z;
    }
    WarpZone_SetVec(&normal, edge[0].x, edge[0].y, edge[0].z);
    WarpZone_Normalize(&normal);
    dir.x = node->exitAim.x - node->exitPos.x;
    dir.y = node->exitAim.y - node->exitPos.y;
    dir.z = node->exitAim.z - node->exitPos.z;
    WarpZone_Normalize(&dir);
}
