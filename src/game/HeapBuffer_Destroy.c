extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *ptr);
extern void MemoryManager_TimedFree(void *p);

#include "game/types/CollisionFile.h"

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
