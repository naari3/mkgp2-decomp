/* CollisionFile, 0x801F98E8..0x801F9AAC: the destructor, then
 * CollisionFile_Load @ 0x801F9954, the constructor. */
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
#include "game/DVDLoad.h"
extern void *CollisionFile_FixupPointers(void *);

}

static inline const char *CollisionTypeName(const CollisionTypeEntry *types, int index) {
    return types[index].name;
}

/* The unsigned index and the accessor above keep the table walked by offset
 * (lwzx) as in the target; types[i].name written here becomes a pointer. */
static inline int CountCollisionTypes(const CollisionTypeEntry *types) {
    int count = 0;
    unsigned int i = 0;
    while (CollisionTypeName(types, i) != 0) { i++; count++; }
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
    CollisionDVDFileInfo file;
    u32 length;
    u32 last;
    int result;
    g_collisionFileCount = CountCollisionTypes(g_collisionFileNames);
    if (DVDOpen(path, &file)) {
        length = (file.length + 31) & ~31;
        if (this->data) {
            OSFreeToHeap(__OSCurrHeap, this->data);
            this->data = 0;
        }
        if (!this->data) {
            this->data = OSAllocFromHeap(__OSCurrHeap, length);
            this->size = length;
        }
        last = file.startAddr + file.length - 1;
        DVDLoad_WaitIfSamePage(file.startAddr);
        result = DVDReadPrio(&file, this->data, length, 0, 2);
        DVDLoad_RecordOpStart(last);
        if (result >= 0) {
            this->collision = CollisionFile_FixupPointers(this->data);
            goto close;
        }
    }
    Free();
    this->collision = 0;
close:
    while (!DVDClose(&file)) {}
    return;
}
