#include "game/types/ClStream.h"

extern unsigned char g_ClStream_Initialized;
extern ClStream g_ClStreams[];
extern unsigned char ClampU8(unsigned char v, unsigned char lo, unsigned char hi);

int ClStream_FadeOut(unsigned int i, unsigned char v) {
    unsigned int bits;
    ClStream *p;
    if (!g_ClStream_Initialized) {
        return 1;
    }
    if (i > 5) {
        return 0;
    }
    bits = ClampU8(v, 1, 7) << 3;
    p = &g_ClStreams[i];
    if (p->state != 0) {
        p->flags |= bits;
    }
    p = g_ClStreams[i].pair;
    if (p != 0 && p->state != 0) {
        p->flags |= bits;
    }
    p = g_ClStreams[i].pair2;
    if (p != 0 && p->state != 0) {
        p->flags |= bits;
    }
    return 1;
}
