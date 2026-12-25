/* 0x8005F5CC..0x8005F65C: the item box table of a course, read by
 * clItemBoxManager's constructor (game/clItemBoxManager.cpp). A unit of its
 * own: the manager's unit inlines every small function it holds, and it
 * calls these two. -inline deferred: reverse address order. */
#include "game/ItemBoxSpawn.h"
#include "game/types/size_t.h"

#include "game/types/operator_new.h"

extern "C" clItemBox *clItemBox_FactoryCreate(const ItemBoxSpawnEntry *entry) {
    if (entry->flags & 1) {
        return new clItemBox(entry->x, entry->z);
    }
    return new clItemBox(entry->x, entry->y, entry->z);
}

unsigned char IsSpawnTableTerminator(const ItemBoxSpawnEntry *entry) {
    return (entry->flags >> 1) & 1;
}
