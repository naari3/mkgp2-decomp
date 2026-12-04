#include "game/types/ZProbe.h"

extern ZProbe *g_zProbeList;
extern void MemoryManager_TimedFree(void *p);

ZProbe *__dt__6ZProbeFv(ZProbe *self, short flag) {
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

void ZProbe_Register(ZProbe *p) {
    ZProbe *it;
    p->next = 0;
    p->active = 0;
    p->x = 0;
    p->y = 0;
    p->z = 0;
    if (g_zProbeList == 0) {
        g_zProbeList = p;
        return;
    }
    for (it = g_zProbeList; it->next != 0; it = it->next) {
    }
    it->next = p;
}

extern void GXPeekZ(unsigned short x, unsigned short y, unsigned int *z);

void ZProbe_SampleAll(void) {
    ZProbe *p;
    for (p = g_zProbeList; p != 0; p = p->next) {
        p->z = 0;
        if (p->active) {
            GXPeekZ(p->x, p->y, &p->z);
        }
    }
}

