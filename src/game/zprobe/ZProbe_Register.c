#include "game/types/ZProbe.h"

extern ZProbe *g_zProbeList;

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
