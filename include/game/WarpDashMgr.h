#ifndef GAME_WARPDASHMGR_H
#define GAME_WARPDASHMGR_H

#include "game/types/WarpZone.h"
#include "game/types/WarpZoneVectorStorage.h"

/* std::vector<WarpZone>; ~WarpZoneVectorStorage is out of line in
 * WarpZoneVector_Insert.cpp. */
struct WarpZoneList : WarpZoneVectorStorage {
    const WarpZone &operator[](unsigned int index) const { return data[index]; }
    ~WarpZoneList() {}
};

struct WarpZoneSet : WarpZoneList {
    ~WarpZoneSet() {}
};

struct WarpZoneSource { const WarpNode *zones; int count; };

struct WarpDashMgr {
    WarpZoneSet zones;       /* 0x00 */
    WarpZoneSet obbs;        /* 0x0C */
    unsigned char enabled;   /* 0x18 */
    WarpDashMgr(int cup, unsigned char course, unsigned char reverse, unsigned char id);
    ~WarpDashMgr();
};

#endif /* GAME_WARPDASHMGR_H */
