extern void MemoryManager_TimedFree(void *);
extern void Sprite_Destroy(void *sprite, int arg);

static inline void FreeBuffer(void *p) {
    if (p != 0) {
        MemoryManager_TimedFree(p);
    }
}

#include "game/types/FlowPanel.h"

void *FlowPanel_Destroy(FlowPanel *self, short flag) {
    int i;

    if (self != 0) {
        if (self->labelB != 0) {
            Sprite_Destroy(self->labelB, 1);
            self->labelB = 0;
        }
        if (self->labelA != 0) {
            Sprite_Destroy(self->labelA, 1);
            self->labelA = 0;
        }
        for (i = 0; i < 3; i++) {
            if (self->icons[i] != 0) {
                FreeBuffer(self->icons[i]);
                self->icons[i] = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            if (self->texts[i] != 0) {
                FreeBuffer(self->texts[i]);
                self->texts[i] = 0;
            }
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
