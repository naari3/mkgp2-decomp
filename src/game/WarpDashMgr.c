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
extern "C" const unsigned int WarpDashMgr_Init_rodata_80326CB0[38] = {0x45431800, 0xC3160000, 0x44FD1000, 0x4555A800, 0xC3160000, 0x44FD1000, 0x45564800, 0xC3160000, 0x45056800, 0x45427800, 0xC3160000, 0x45056800, 0xC5D9D000, 0x00000000, 0xC4E77000, 0xC5D9D000, 0x00000000, 0xC5064000, 0x42B40000, 0xC5ADA000, 0xC3480000, 0x45A21400, 0xC5ADA000, 0xC3480000, 0x45AB5C00, 0xC5B11000, 0xC3480000, 0x45ABAC00, 0xC5B11000, 0xC3480000, 0x45A1C400, 0x45701800, 0x43960000, 0xC4DFC000, 0x45815400, 0x43960000, 0xC4DFC000, 0x42B40000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80326D48[38] = {0x45815400, 0x43960000, 0xC4D98000, 0x45701800, 0x43960000, 0xC4D98000, 0x456F7800, 0x43960000, 0xC4E74000, 0x4581A400, 0x43960000, 0xC4E74000, 0xC5AF3000, 0xC3480000, 0x45AB5C00, 0xC5AF3000, 0xC3480000, 0x45A21000, 0xC2B40000, 0xC5D84000, 0x00000000, 0xC5064800, 0xC5D84000, 0x00000000, 0xC4E77000, 0xC5DBB000, 0x00000000, 0xC4E63000, 0xC5DBB000, 0x00000000, 0xC506E800, 0x4555A800, 0xC3160000, 0x4501A000, 0x45431800, 0xC3160000, 0x4501A000, 0xC2B40000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80326DE0[38] = {0x45431800, 0xC3160000, 0x44FD1000, 0x4555A800, 0xC3160000, 0x44FD1000, 0x45564800, 0xC3160000, 0x45056800, 0x45427800, 0xC3160000, 0x45056800, 0xC54D8800, 0x434D0000, 0xC557A800, 0xC53AF800, 0x434D0000, 0xC557A000, 0x00000000, 0xC5C374CD, 0xC52B5000, 0x4595BF33, 0xC5BED0CD, 0xC52B5000, 0x459DC8CD, 0xC5C1A266, 0xC52B5000, 0x459FC59A, 0xC5C69733, 0xC52B5000, 0x4597319A, 0x45701800, 0x43960000, 0xC4DFC000, 0x45815400, 0x43960000, 0xC4DFC000, 0x42700000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80326E78[38] = {0x45815400, 0x43960000, 0xC4D98000, 0x45701800, 0x43960000, 0xC4D98000, 0x456F7800, 0x43960000, 0xC4E74000, 0x4581A400, 0x43960000, 0xC4E74000, 0xC5BED0CD, 0xC3F90000, 0x459DC8CD, 0xC5C374CD, 0xC3F90000, 0x4595BF33, 0xC2700000, 0xC53AF800, 0xC5446000, 0xC54A8000, 0xC54D8800, 0xC5446000, 0xC54A8000, 0xC54E2800, 0xC5446000, 0xC5516000, 0xC53A5800, 0xC5446000, 0xC5516000, 0x4555A800, 0xC3160000, 0x4501A800, 0x45431800, 0xC3160000, 0x4501A800, 0x00000000};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80326F10[4] = {{(const WarpNode *)WarpDashMgr_Init_rodata_80326CB0, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80326D48, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80326DE0, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80326E78, 2}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80326F30[76] = {0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0xC5B0C000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45ABB000, 0xC5B0C000, 0xC3480000, 0x45ABB000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2B40000, 0xC5DB6000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC4E62000, 0xC5DB6000, 0x00000000, 0xC4E62000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42B40000, 0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327060[76] = {0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC5DB6000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC4E62000, 0xC5DB6000, 0x00000000, 0xC4E62000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2B40000, 0xC5B0C000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45ABB000, 0xC5B0C000, 0xC3480000, 0x45ABB000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42B40000, 0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327190[76] = {0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0xC5B5D000, 0xC52B5000, 0x458D6800, 0xC5B0E800, 0xC52B5000, 0x4595B000, 0xC5C11800, 0xC52B5000, 0x459F4800, 0xC5C61000, 0xC52B5000, 0x4596E800, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2700000, 0xC54E3000, 0x434D0000, 0xC55AC000, 0xC53A5000, 0x434D0000, 0xC55AC000, 0xC53A5000, 0x434D0000, 0xC52B4000, 0xC54E3000, 0x434D0000, 0xC52B4000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_803272C0[76] = {0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC54E3000, 0xC5446000, 0xC555C000, 0xC53A5000, 0xC5446000, 0xC555C000, 0xC53A5000, 0xC5446000, 0xC52B4000, 0xC54E3000, 0xC5446000, 0xC52B4000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC5B5B800, 0xC3F90000, 0x458D6800, 0xC5B0E000, 0xC3F90000, 0x45959800, 0xC5C11800, 0xC3F90000, 0x459F4800, 0xC5C61000, 0xC3F90000, 0x4596E800, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42F00000, 0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_803273F0[4] = {{(const WarpNode *)WarpDashMgr_Init_rodata_80326F30, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327060, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327190, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_803272C0, 4}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327410[38] = {0x45431800, 0xC3160000, 0x44FD1000, 0x4555A800, 0xC3160000, 0x44FD1000, 0x45564800, 0xC3160000, 0x45056800, 0x45427800, 0xC3160000, 0x45056800, 0xC5D9D000, 0x00000000, 0xC4E77000, 0xC5D9D000, 0x00000000, 0xC5064000, 0x42B40000, 0xC5ADA000, 0xC3480000, 0x45A21400, 0xC5ADA000, 0xC3480000, 0x45AB5C00, 0xC5B11000, 0xC3480000, 0x45ABAC00, 0xC5B11000, 0xC3480000, 0x45A1C400, 0x45701800, 0x43960000, 0xC4DFC000, 0x45815400, 0x43960000, 0xC4DFC000, 0x42B40000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_803274A8[38] = {0x45815400, 0x43960000, 0xC4D98000, 0x45701800, 0x43960000, 0xC4D98000, 0x456F7800, 0x43960000, 0xC4E74000, 0x4581A400, 0x43960000, 0xC4E74000, 0xC5AF3000, 0xC3480000, 0x45AB5C00, 0xC5AF3000, 0xC3480000, 0x45A21000, 0xC2B40000, 0xC5D84000, 0x00000000, 0xC5064800, 0xC5D84000, 0x00000000, 0xC4E77000, 0xC5DBB000, 0x00000000, 0xC4E63000, 0xC5DBB000, 0x00000000, 0xC506E800, 0x4555A800, 0xC3160000, 0x4501A000, 0x45431800, 0xC3160000, 0x4501A000, 0xC2B40000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327540[38] = {0x45431800, 0xC3160000, 0x44FD1000, 0x4555A800, 0xC3160000, 0x44FD1000, 0x45564800, 0xC3160000, 0x45056800, 0x45427800, 0xC3160000, 0x45056800, 0xC54D8800, 0x434D0000, 0xC557A800, 0xC53AF800, 0x434D0000, 0xC557A000, 0x00000000, 0xC5C374CD, 0xC52B5000, 0x4595BF33, 0xC5BED0CD, 0xC52B5000, 0x459DC8CD, 0xC5C1A266, 0xC52B5000, 0x459FC59A, 0xC5C69733, 0xC52B5000, 0x4597319A, 0x45701800, 0x43960000, 0xC4DFC000, 0x45815400, 0x43960000, 0xC4DFC000, 0x42700000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_803275D8[38] = {0x45815400, 0x43960000, 0xC4D98000, 0x45701800, 0x43960000, 0xC4D98000, 0x456F7800, 0x43960000, 0xC4E74000, 0x4581A400, 0x43960000, 0xC4E74000, 0xC5BED0CD, 0xC3F90000, 0x459DC8CD, 0xC5C374CD, 0xC3F90000, 0x4595BF33, 0xC2700000, 0xC53AF800, 0xC5446000, 0xC54A8000, 0xC54D8800, 0xC5446000, 0xC54A8000, 0xC54E2800, 0xC5446000, 0xC5516000, 0xC53A5800, 0xC5446000, 0xC5516000, 0x4555A800, 0xC3160000, 0x4501A800, 0x45431800, 0xC3160000, 0x4501A800, 0x00000000};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327670[4] = {{(const WarpNode *)WarpDashMgr_Init_rodata_80327410, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_803274A8, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327540, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_803275D8, 2}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327690[76] = {0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0xC5B0C000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45ABB000, 0xC5B0C000, 0xC3480000, 0x45ABB000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2B40000, 0xC5DB6000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC4E62000, 0xC5DB6000, 0x00000000, 0xC4E62000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42B40000, 0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_803277C0[76] = {0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC5DB6000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC506F000, 0xC5C8A000, 0x00000000, 0xC4E62000, 0xC5DB6000, 0x00000000, 0xC4E62000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2B40000, 0xC5B0C000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45A1C000, 0xC59E0000, 0xC3480000, 0x45ABB000, 0xC5B0C000, 0xC3480000, 0x45ABB000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42B40000, 0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_803278F0[76] = {0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0xC5AB2000, 0xC52B5000, 0x45878333, 0xC5A62B33, 0xC52B5000, 0x458EFF33, 0xC5C11800, 0xC52B5000, 0x459F4800, 0xC5C61000, 0xC52B5000, 0x4596E800, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2700000, 0xC54E3000, 0x434D0000, 0xC55AC000, 0xC53A5000, 0x434D0000, 0xC55AC000, 0xC53A5000, 0x434D0000, 0xC52B4000, 0xC54E3000, 0x434D0000, 0xC52B4000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327A20[76] = {0x456F7000, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC4E62000, 0x4581A800, 0x43960000, 0xC49B0000, 0x456F7000, 0x43960000, 0xC49B0000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC54E3000, 0xC5446000, 0xC555C000, 0xC53A5000, 0xC5446000, 0xC555C000, 0xC53A5000, 0xC5446000, 0xC52B4000, 0xC54E3000, 0xC5446000, 0xC52B4000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC5B5B800, 0xC3F90000, 0x458D6800, 0xC5B0E000, 0xC3F90000, 0x45959800, 0xC5C11800, 0xC3F90000, 0x459F4800, 0xC5C61000, 0xC3F90000, 0x4596E800, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42F00000, 0x45427000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x44BE8000, 0x45565000, 0xC3160000, 0x4504C000, 0x45427000, 0xC3160000, 0x4504C000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327B50[4] = {{(const WarpNode *)WarpDashMgr_Init_rodata_80327690, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_803277C0, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_803278F0, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327A20, 4}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327B70[38] = {0xC4402000, 0x42940000, 0x433E0000, 0xC4402000, 0x42940000, 0xC2DC0000, 0xC4272000, 0x42940000, 0xC2F00000, 0xC4272000, 0x42940000, 0x43480000, 0x461E9800, 0x00000000, 0x44480000, 0x4619E800, 0x00000000, 0x44480000, 0x42B40000, 0x461C0C00, 0x00000000, 0xC6179000, 0x46175C00, 0x00000000, 0xC6179000, 0x46173400, 0x00000000, 0xC6192000, 0x461C3400, 0x00000000, 0xC6192000, 0xC56C1000, 0x43960000, 0xC5D56400, 0xC5597800, 0x43960000, 0xC5D43000, 0x432CB333};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327C08[38] = {0xC5597800, 0x43960000, 0xC5D43000, 0xC56C1000, 0x43960000, 0xC5D56000, 0xC56BE000, 0x43960000, 0xC5D88000, 0xC5580800, 0x43960000, 0xC5D74000, 0x46175C00, 0x00000000, 0xC6179000, 0x461C0C00, 0x00000000, 0xC6179000, 0xC32C0000, 0x4619E800, 0x00000000, 0x44480000, 0x461E9800, 0x00000000, 0x44480000, 0x461EC000, 0x00000000, 0x44610000, 0x4619C000, 0x00000000, 0x44610000, 0xC4402000, 0x42940000, 0xC2DC0000, 0xC4402000, 0x42940000, 0x433E0000, 0xC2B40000};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327CA0[4] = {{0, -1}, {0, -1}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327B70, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327C08, 2}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327CC0[76] = {0xC56BE666, 0x00000000, 0xC5D88666, 0xC5580CCD, 0x00000000, 0xC5D740CD, 0xC55CD333, 0x00000000, 0xC5C4A800, 0xC570A800, 0x00000000, 0xC5C5ECCD, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC0E9999A, 0x46172E00, 0x00000000, 0xC60FC000, 0x46172E00, 0x00000000, 0xC6192000, 0x461C3A00, 0x00000000, 0xC6192000, 0x461C3A00, 0x00000000, 0xC60FC000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC49E9000, 0x00000000, 0xC2F00000, 0xC4272000, 0x00000000, 0xC2F00000, 0xC4272000, 0x00000000, 0x43480000, 0xC49E9000, 0x00000000, 0x43480000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42B40000, 0x4619C000, 0x00000000, 0x44610000, 0x4619C000, 0x00000000, 0x43960000, 0x461EC000, 0x00000000, 0x43960000, 0x461EC000, 0x00000000, 0x44610000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327DF0[76] = {0xC56BE666, 0x00000000, 0xC5D88666, 0xC5580CCD, 0x00000000, 0xC5D740CD, 0xC55CD333, 0x00000000, 0xC5C4A800, 0xC570A800, 0x00000000, 0xC5C5ECCD, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x432CB333, 0x46172E00, 0x00000000, 0xC60FC000, 0x46172E00, 0x00000000, 0xC6192000, 0x461C3A00, 0x00000000, 0xC6192000, 0x461C3A00, 0x00000000, 0xC60FC000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0xC49E9000, 0x00000000, 0xC2F00000, 0xC4272000, 0x00000000, 0xC2F00000, 0xC4272000, 0x00000000, 0x43480000, 0xC49E9000, 0x00000000, 0x43480000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0xC2B40000, 0x4619C000, 0x00000000, 0x44610000, 0x4619C000, 0x00000000, 0x43960000, 0x461EC000, 0x00000000, 0x43960000, 0x461EC000, 0x00000000, 0x44610000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80327F20[4] = {{0, -1}, {0, -1}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327CC0, 4}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327DF0, 4}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327F40[19] = {0xC479A7AE, 0x441A4A3D, 0xC6AFDC66, 0xC4A19E14, 0x441A4A3D, 0xC6AFDC66, 0xC4A2DE14, 0x441A4A3D, 0xC6B0A466, 0xC47727AE, 0x441A4A3D, 0xC6B0A466, 0xC4BDDE66, 0x44B6AF0A, 0x440FC47B, 0xC4DC87AE, 0x44B6AF0A, 0x43CE3333, 0xC2063333};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327F8C[19] = {0xC4DC87AE, 0x44B6AF0A, 0x43CE3333, 0xC4BDDE66, 0x44B6AF0A, 0x440FC47B, 0xC4C3BC29, 0x44B6AF0A, 0x4425FC29, 0xC4E47AE1, 0x44B6AF0A, 0x43F51C29, 0xC4A19E14, 0x441A4A3D, 0xC6AFDC66, 0xC479A7AE, 0x441A4A3D, 0xC6AFDC66, 0x42063333};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80327FD8[19] = {0xC5A28CF6, 0x43EE70A4, 0xC50C735C, 0xC59B1733, 0x43EE70A4, 0xC501B0A4, 0xC59CAA52, 0x43EE70A4, 0xC4F882E1, 0xC5A4A1C3, 0x43EE70A4, 0xC507BF33, 0x444273D7, 0x44B6AF0A, 0x43CE3333, 0x44052148, 0x44B6AF0A, 0x440FC47B, 0xC2DDB333};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80328024[19] = {0x44052148, 0x44B6AF0A, 0x440FC47B, 0x444273D7, 0x44B6AF0A, 0x43CE3333, 0x44525A3D, 0x44B6AF0A, 0x43F51C29, 0x4410DCCD, 0x44B6AF0A, 0x4425FC29, 0xC59B1733, 0x43EE70A4, 0xC501B0A4, 0xC5A28CF6, 0x43EE70A4, 0xC50C735C, 0x42DDB333};
extern "C" const WarpZoneSource WarpDashMgr_Init_rodata_80328070[4] = {{(const WarpNode *)WarpDashMgr_Init_rodata_80327F40, 1}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327F8C, 1}, {(const WarpNode *)WarpDashMgr_Init_rodata_80327FD8, 1}, {(const WarpNode *)WarpDashMgr_Init_rodata_80328024, 1}};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80328090[38] = {0xC4A2DE14, 0x00000000, 0xC6ABF433, 0xC4A2DE14, 0x00000000, 0xC6B0A466, 0xC47727AE, 0x00000000, 0xC6B0A466, 0xC47727AE, 0x00000000, 0xC6ABF433, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43340000, 0xC49A48F6, 0x00000000, 0x4323E3D7, 0xC4C3BC29, 0x00000000, 0x4425FC29, 0xC4E47AE1, 0x00000000, 0x43F51C29, 0xC4BB07AE, 0x00000000, 0xC11D47AE, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43127333};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80328128[38] = {0xC49A48F6, 0x00000000, 0x4323E3D7, 0xC4C3BC29, 0x00000000, 0x4425FC29, 0xC4E47AE1, 0x00000000, 0x43F51C29, 0xC4BB07AE, 0x00000000, 0xC11D47AE, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43A3399A, 0xC4A2DE14, 0x00000000, 0xC6ABF433, 0xC4A2DE14, 0x00000000, 0xC6B0A466, 0xC47727AE, 0x00000000, 0xC6B0A466, 0xC47727AE, 0x00000000, 0xC6ABF433, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x00000000};
extern "C" const unsigned int WarpDashMgr_Init_rodata_803281C0[38] = {0xC591B27B, 0x00000000, 0xC51AABAE, 0xC59CAA52, 0x00000000, 0xC4F882E1, 0xC5A4A1C3, 0x00000000, 0xC507BF33, 0xC599AA00, 0x00000000, 0xC5262971, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43A2199A, 0x43FEE7AE, 0x00000000, 0xC11D47AE, 0x44525A3D, 0x00000000, 0x43F51C29, 0x4410DCCD, 0x00000000, 0x4425FC29, 0x4377D99A, 0x00000000, 0x4323E3D7, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43558CCD};
extern "C" const unsigned int WarpDashMgr_Init_rodata_80328258[38] = {0x43FEE7AE, 0x00000000, 0xC11D47AE, 0x44525A3D, 0x00000000, 0x43F51C29, 0x4410DCCD, 0x00000000, 0x4425FC29, 0x4377D99A, 0x00000000, 0x4323E3D7, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x42063333, 0xC591B27B, 0x00000000, 0xC51AABAE, 0xC59CAA52, 0x00000000, 0xC4F882E1, 0xC5A4A1C3, 0x00000000, 0xC507BF33, 0xC599AA00, 0x00000000, 0xC5262971, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000, 0x43103333};
extern "C" const WarpZoneSource lbl_803282F0[4] = {{(const WarpNode *)WarpDashMgr_Init_rodata_80328090, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80328128, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_803281C0, 2}, {(const WarpNode *)WarpDashMgr_Init_rodata_80328258, 2}};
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
