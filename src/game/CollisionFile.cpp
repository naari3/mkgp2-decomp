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

typedef struct CollisionTypeEntry {
    const char *name;
    u32 type;
} CollisionTypeEntry;

extern CollisionTypeEntry g_collisionFileNames[];
extern int g_collisionFileCount;
extern void *__OSCurrHeap;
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
