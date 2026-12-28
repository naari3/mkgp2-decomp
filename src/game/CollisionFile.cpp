/* CollisionFile, 0x801F98E8..0x801F9AAC: the destructor, then
 * the constructor @ 0x801F9954. */
extern "C" {

typedef unsigned long u32;
/* DVDFileInfo ABI from dolphin/dvd.h; its umbrella headers require a
 * different C library include profile from the game translation units. */
typedef struct CollisionDVDFileInfo {
    unsigned char commandBlock[0x30];
    u32 startAddr;
    u32 length;
    void *callback;
} CollisionDVDFileInfo;
extern int DVDOpen(const char *, CollisionDVDFileInfo *);
extern int DVDReadPrio(CollisionDVDFileInfo *, void *, int, int, int);
extern int DVDClose(CollisionDVDFileInfo *);

}

#include "game/types/CollisionFile.h"

extern "C" {
/* The collision file of each course, short and long layout. */
typedef struct CollisionTypeEntry {
    const char *name;
    const char *longName;
    int CountCollisionTypes() const;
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
#include "game/CollisionFile_FixupPointers.h"

#include "game/types/operator_new.h"

}

static const char *CollisionTypeName(const CollisionTypeEntry *types, int index) {
    return types[index].name;
}

/* The unsigned index and the accessor above keep the table walked by offset
 * (lwzx) as in the target; types[i].name written here becomes a pointer. */
inline int CollisionTypeEntry::CountCollisionTypes() const {
    int count = 0;
    unsigned int i = 0;
    while (CollisionTypeName(this, i) != 0) { i++; count++; }
    return count;
}

inline void CollisionFile::Free() {
    if (data != 0) {
        OSFreeToHeap(__OSCurrHeap, data);
        data = 0;
        size = 0;
    }
}

/* Reads the file at `path`; `file` is closed by the caller. */
inline void CollisionFile::Load(const char *path, DVDFileInfo *file) {
    if (DVDOpen(path, file)) {
        unsigned long length = (file->length + 31) & ~31;
        if (data) {
            OSFreeToHeap(__OSCurrHeap, data);
            data = 0;
        }
        if (!data) {
            data = OSAllocFromHeap(__OSCurrHeap, length);
            size = length;
        }
        unsigned long last = file->startAddr + file->length - 1;
        DVDLoad_WaitIfSamePage(file->startAddr);
        int result = DVDReadPrio(file, data, length, 0, 2);
        DVDLoad_RecordOpStart(last);
        if (result >= 0) {
            collision = CollisionFile_FixupPointers(data);
            return;
        }
    }
    Free();
    collision = 0;
}

CollisionFile::CollisionFile(const char *path) : size(0), data(0), collision(0) {
    DVDFileInfo file;
    g_collisionFileCount = g_collisionFileNames->CountCollisionTypes();
    Load(path, &file);
    while (!DVDClose(&file)) {}
}

/* The destructor, first in .text. */
CollisionFile::~CollisionFile() {
    Free();
}
