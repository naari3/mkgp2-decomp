#include "game/types/ZProbe.h"

extern ZProbe *g_zProbeList;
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
