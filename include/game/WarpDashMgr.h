#ifndef GAME_WARPDASHMGR_H
#define GAME_WARPDASHMGR_H

#include "game/types/WarpZone.h"
extern "C++" {
#include <vector>
}

/* The image's WarpZone::operator= (0x800AA868) is a 0x20-byte function that
 * calls itself. Nothing reaches it at run time: the lists are only filled
 * by reserve + push_back, which copy-construct. It is defined here and not
 * in WarpZone.h because its .text comes after <algorithm>'s, while
 * ~WarpZone (WarpZone.h) comes before <vector>'s. */
inline WarpZone &WarpZone::operator=(const WarpZone &rhs) { return *this = rhs; }

typedef std::vector<WarpZone> WarpZoneSet;

struct WarpZoneSource { const WarpNode *zones; int count; };

struct WarpDashMgr {
    WarpZoneSet zones;       /* 0x00 */
    WarpZoneSet obbs;        /* 0x0C */
    unsigned char enabled;   /* 0x18 */
    WarpDashMgr(int cup, unsigned char course, unsigned char reverse, unsigned char id);
    ~WarpDashMgr();
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id);
struct WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char course, unsigned char reverse, unsigned char id);
void WarpZone_CalcExitPosition(struct WarpDashMgr *mgr, int zone, float *ox, float *oy, float *oz, float *speed, float x, float y, float z);
int WarpZone_FindContaining(struct WarpDashMgr *mgr, float x, float y, float z);

#ifdef __cplusplus
}
#endif

#endif /* GAME_WARPDASHMGR_H */
