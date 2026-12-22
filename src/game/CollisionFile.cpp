/* CollisionFile, 0x801F98E8..0x801F9AAC: CollisionFile_Destroy, then
 * CollisionFile_Load @ 0x801F9954, the constructor.
 * Native member initialization plus the inline type-count helper recover
 * the shared zero and indexed table walk. Remaining mismatch: the two
 * loop increments are scheduled in the opposite order (99.74419%). */
#pragma opt_strength_reduction off
extern "C" {
#include "game/CollisionFile_Load_private.h"

}

#include "game/types/CollisionFile.h"

extern "C" {

/* The collision file of each course, short and long layout. */
typedef struct CollisionTypeEntry {
    const char *name;
    const char *longName;
} CollisionTypeEntry;

const CollisionTypeEntry g_collisionFileNames[14] = {
    { "grd_short.bin", "grd_long.bin" },
    { "mr_highway_short.bin", "mr_highway_long.bin" },
    { "dk_jungle_short.bin", "dk_jungle_long.bin" },
    { "wc_dcity_short.bin", "wc_dcity_long.bin" },
    { "pc_land_short.bin", "pc_land_long.bin" },
    { "kp_castle_short.bin", "kp_castle_long.bin" },
    { "rb_road_short.bin", "rb_road_long.bin" },
    { "mr_highway_challenge.bin", "mr_highway_challenge.bin" },
    { "dk_jungle_short.bin", "dk_jungle_long.bin" },
    { "wc_dcity_short.bin", "wc_dcity_long.bin" },
    { "pc_land_short.bin", "pc_land_long.bin" },
    { "kp_castle_short.bin", "kp_castle_long.bin" },
    { "rb_road_short.bin", "rb_road_long.bin" },
    { 0, 0 },
};
int g_collisionFileCount;
#include "game/OSAlloc_Game.h"
extern void OSFreeToHeap(void *, void *);
extern void *OSAllocFromHeap(void *, u32);
extern void DVDLoad_WaitIfSamePage(u32);
extern void DVDLoad_RecordOpStart(u32);
extern void *CollisionFile_FixupPointers(void *);

}

static inline int CountCollisionTypes(const CollisionTypeEntry *types) {
    int count = 0;
    int i = 0;
    while (types[i].name != 0) { i++; count++; }
    return count;
}

extern "C" {
extern void MemoryManager_TimedFree(void *p);

/* The destructor, first in .text. */
CollisionFile *CollisionFile_Destroy(CollisionFile *self, short flag) {
    if (self != 0) {
        if (self->data != 0) {
            OSFreeToHeap(__OSCurrHeap, self->data);
            self->data = 0;
            self->size = 0;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

}

CollisionFile::CollisionFile(const char *path) : size(0), data(0), collision(0) {
    CollisionFile *self = this;
    CollisionDVDFileInfo file;
    u32 length;
    u32 last;
    int result;
    g_collisionFileCount = CountCollisionTypes(g_collisionFileNames);
    if (DVDOpen(path, &file)) {
        length = (file.length + 31) & ~31;
        if (self->data) {
            OSFreeToHeap(__OSCurrHeap, self->data);
            self->data = 0;
        }
        if (!self->data) {
            self->data = OSAllocFromHeap(__OSCurrHeap, length);
            self->size = length;
        }
        last = file.startAddr + file.length - 1;
        DVDLoad_WaitIfSamePage(file.startAddr);
        result = DVDReadPrio(&file, self->data, length, 0, 2);
        DVDLoad_RecordOpStart(last);
        if (result >= 0) {
            self->collision = CollisionFile_FixupPointers(self->data);
            goto close;
        }
    }
    if (self->data) {
        OSFreeToHeap(__OSCurrHeap, self->data);
        self->data = 0;
        self->size = 0;
    }
    self->collision = 0;
close:
    while (!DVDClose(&file)) {}
    return;
}
