#ifndef GAME_OBJTABLE_ZONETABLE_H
#define GAME_OBJTABLE_ZONETABLE_H

/* game/objtable/ZoneTable.cpp: the extra zone volumes some courses add,
 * built when a race starts (g_zoneTable). */

#include "game/types/ZoneVolume.h"

/* The extra zone volumes of the current course (objtable/ZoneTable.cpp). */
struct ZoneTable {
    ZoneVolume **items;
    int count;
    ZoneTable();
    ~ZoneTable();
    /* The first zone that contains pos, or -1. */
    int FindContaining(Vec *pos);
};

extern "C" {
ZoneTable *ZoneTable_Get(void);
void ZoneTable_Destroy(void);
void ZoneTable_Create(void);
}

#endif /* GAME_OBJTABLE_ZONETABLE_H */
