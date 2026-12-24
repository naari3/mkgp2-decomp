/* CollisionFile, 0x801F98E8..0x801F9AAC: the destructor, then
 * CollisionFile_Load @ 0x801F9954, the constructor. */
/* fakematch (pragma): opt_strength_reduction off for the file. The count
 * loop in the constructor walks the name table with a byte offset
 * (`lwzx r0, rBase, rOff; addi rOff, rOff, 8`); with strength reduction on
 * the compiler always makes it a pointer (`lwz r0, 0(rP)`, one instruction
 * shorter). natural: the same code without the pragma.
 * Tried 12-24 without the pragma, all 85 instructions against 86: the loop
 * on the global instead of the parameter, one variable for index and
 * count, a for loop, `for (;;)` with a break, a goto loop, a walking
 * pointer, an unsigned or unsigned long index, `i = count`, an explicit
 * byte offset through a char pointer, the table seen as pairs
 * (`t[i][0]`), `t[i * 2]`, and `t[i]` with i stepping by 2. */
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
#include "game/DVDLoad.h"
extern void *CollisionFile_FixupPointers(void *);

}

static inline int CountCollisionTypes(const CollisionTypeEntry *types) {
    int count = 0;
    int i = 0;
    while (types[i].name != 0) { i++; count++; }
    return count;
}

extern "C" {
#include "game/MemoryManager_Alloc.h"

inline void CollisionFile::Free() {
    if (data != 0) {
        OSFreeToHeap(__OSCurrHeap, data);
        data = 0;
        size = 0;
    }
}

/* The destructor, first in .text. */
extern "C++" CollisionFile::~CollisionFile() {
    Free();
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
    Free();
    self->collision = 0;
close:
    while (!DVDClose(&file)) {}
    return;
}
