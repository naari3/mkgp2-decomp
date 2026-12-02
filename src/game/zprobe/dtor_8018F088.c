#include "game/types/ZProbe.h"

extern ZProbe *g_zProbeList;
extern void MemoryManager_TimedFree(void *p);

ZProbe *dtor_8018F088(ZProbe *self, short flag) {
    ZProbe *it;
    if (self != 0) {
        if (g_zProbeList == self) {
            g_zProbeList = self->next;
        } else {
            for (it = g_zProbeList; it->next != self; it = it->next) {
            }
            it->next = self->next;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
