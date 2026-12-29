/* 0x8005F5CC..0x8005F65C: the item box table of a course, read by
 * clItemBoxManager's constructor (game/clItemBoxManager.cpp). A unit of its
 * own: the manager's unit inlines every small function it holds, and it
 * calls these two. -inline deferred: reverse address order. */
#include "game/types/clItemBox.h"
#include "game/types/SpawnRow.h"
#include "game/types/size_t.h"

#include "game/types/operator_new.h"

/* The row's box: flag 1 sets it on the ground at (x, z), else at (x, y, z). */
clItemBox *SpawnRow::CreateItemBox() const {
    if (flags & SPAWN_ON_GROUND) {
        return new clItemBox(x, z);
    }
    return new clItemBox(x, y, z);
}

/* Flag 2 ends the table. */
unsigned char SpawnRow::IsEnd() const {
    return (flags >> 1) & 1;
}
