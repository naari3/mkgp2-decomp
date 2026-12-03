#include "game/types/DisplayContext.h"

extern void *__OSCurrHeap;
extern void OSFreeToHeap(void *heap, void *p);
extern void MemoryManager_TimedFree(void *);

/* DisplayContext destructor: frees the entry table and the font buffer. */
DisplayContext *DisplayContext_Dtor(DisplayContext *self, short flag) {
    if (self != 0) {
        if (self->entries != 0) {
            OSFreeToHeap(__OSCurrHeap, self->entries);
            self->entries = 0;
        }
        if (self->fifo != 0) {
            OSFreeToHeap(__OSCurrHeap, self->fifo);
            self->fifo = 0;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
