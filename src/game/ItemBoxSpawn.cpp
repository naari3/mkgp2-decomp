/* 0x8005F5CC..0x8005F65C: the item box table of a course, read by
 * clItemBoxManager's constructor (game/clItemBoxManager.cpp). A unit of its
 * own: the manager's unit inlines every small function it holds, and it
 * calls these two. -inline deferred: reverse address order. */
#include "game/types/clItemBox.h"
#include "game/types/SpawnRow.h"
#include "game/types/size_t.h"

#include "game/types/operator_new.h"

clItemBox *SpawnRow::CreateItemBox() const {
    if (this->flags & 1) {
        return new clItemBox(this->x, this->z);
    }
    return new clItemBox(this->x, this->y, this->z);
}

unsigned char SpawnRow::IsEnd() const {
    return (this->flags >> 1) & 1;
}
