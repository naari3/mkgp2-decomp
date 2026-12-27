/* ZProbe (0x8018F088..0x8018F1B0): screen points whose depth is read back
 * after each frame (ZProbe_SampleAll); clLensFlare uses one. */
#include "game/types/ZProbe.h"

extern "C" {
ZProbe *g_zProbeList;
}

ZProbe::~ZProbe() {
    ZProbe *it;
    if (g_zProbeList == this) {
        g_zProbeList = next;
    } else {
        for (it = g_zProbeList; it->next != this; it = it->next) {
        }
        it->next = next;
    }
}

ZProbe::ZProbe() {
    ZProbe *it;
    next = 0;
    active = 0;
    x = 0;
    y = 0;
    z = 0;
    if (g_zProbeList == 0) {
        g_zProbeList = this;
        return;
    }
    for (it = g_zProbeList; it->next != 0; it = it->next) {
    }
    it->next = this;
}

extern "C" void GXPeekZ(unsigned short x, unsigned short y, unsigned int *z);

extern "C" void ZProbe_SampleAll(void) {
    ZProbe *p;
    for (p = g_zProbeList; p != 0; p = p->next) {
        p->z = 0;
        if (p->active) {
            GXPeekZ(p->x, p->y, &p->z);
        }
    }
}
