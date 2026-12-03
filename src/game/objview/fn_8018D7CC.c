#include "game/types/RainScreen.h"

extern void Object_DtorWithGXSync(void *obj, int flag);
extern void MemoryManager_TimedFree(void *p);

/* RainScreen_Dtor: RainScreen's destructor (frees the model). */
RainScreen *RainScreen_Dtor(RainScreen *self, short flag) {
    if (self != 0) {
        if (self->model != 0) {
            Object_DtorWithGXSync(self->model, 1);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
