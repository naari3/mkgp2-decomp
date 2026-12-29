/* CollisionFile, 0x801F98E8..0x801F9AAC: the destructor, then
 * the constructor @ 0x801F9954. */
extern "C" {
#include "dolphin/dvd.h"

}

#include "game/types/CollisionFile.h"

extern "C" {

/* The collision file of each course, two names per course: short and long
 * layout. */
extern const char *const g_collisionFileNames[] = {
    "grd_short.bin", "grd_long.bin",
    "mr_highway_short.bin", "mr_highway_long.bin",
    "dk_jungle_short.bin", "dk_jungle_long.bin",
    "wc_dcity_short.bin", "wc_dcity_long.bin",
    "pc_land_short.bin", "pc_land_long.bin",
    "kp_castle_short.bin", "kp_castle_long.bin",
    "rb_road_short.bin", "rb_road_long.bin",
    "mr_highway_challenge.bin", "mr_highway_challenge.bin",
    "dk_jungle_short.bin", "dk_jungle_long.bin",
    "wc_dcity_short.bin", "wc_dcity_long.bin",
    "pc_land_short.bin", "pc_land_long.bin",
    "kp_castle_short.bin", "kp_castle_long.bin",
    "rb_road_short.bin", "rb_road_long.bin",
    0, 0,
};
int g_collisionFileCount;
#include "game/OSAlloc_Game.h"
#include "game/DVDLoad.h"
#include "game/CollisionFile_FixupPointers.h"

#include "game/types/operator_new.h"

}

/* index: course * 2, plus 1 for the long layout. The table is flat: as
 * [14][2], or as structs of two names, the count below differs. */
static const char *CollisionFileName(int index) {
    return g_collisionFileNames[index];
}

inline int CountCollisionFiles() {
    int count = 0;
    while (CollisionFileName(count * 2) != 0) {
        count++;
    }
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
    g_collisionFileCount = CountCollisionFiles();
    Load(path, &file);
    while (!DVDClose(&file)) {}
}

/* The destructor, first in .text. */
CollisionFile::~CollisionFile() {
    Free();
}
