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
    WarpZoneSet zones;       /* 0x00 the warp zones */
    WarpZoneSet dashZones;   /* 0x0C */
    unsigned char enabled;   /* 0x18 */
    WarpDashMgr(int cup, unsigned char shortRound, unsigned char reverse, unsigned char id);
    ~WarpDashMgr();

    /* The warp zone / dash zone containing the point, or -1. */
    int FindWarpZone(float x, float y, float z);
    int FindDashZone(float x, float y, float z);
    /* Where a kart at (x, y, z) in a warp zone comes out, and its heading. */
    void CalcExitPosition(int zone, float *ox, float *oy, float *oz, float *yaw, float x, float y, float z);
    /* The heading a dash zone turns the kart to. */
    void GetDashYaw(int zone, float *yaw);
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

WarpDashMgr *WarpDashMgr_GetInstance(unsigned char id);
WarpDashMgr *WarpDashMgr_GetOrCreate(int cup, unsigned char shortRound, unsigned char reverse, unsigned char id);

}

#endif /* GAME_WARPDASHMGR_H */
